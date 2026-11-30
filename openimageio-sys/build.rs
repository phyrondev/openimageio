use log::error;
use std::{
    env, fs,
    path::{Path, PathBuf},
};

/// babble's `bbl_translate_binding` takes the system include list from
/// `c++ -v`, and `bbl-translate` links its own libclang (17 here). If `c++`
/// is a newer clang, that list puts the newer clang's resource headers first
/// and libstdc++'s `<cstdint>` fails to parse in `bbl-translate`. GCC's list
/// works with any libclang. This points `c++` at `g++` (or at `BBL_CXX`) for
/// the babble step only: it returns a `PATH` with a directory in `out_dir`
/// first that holds a `c++` symlink. `None` if no such compiler is found.
#[cfg(unix)]
fn babble_path(out_dir: &Path) -> Option<std::ffi::OsString> {
    println!("cargo:rerun-if-env-changed=BBL_CXX");
    let path = env::var_os("PATH")?;
    let compiler = match env::var_os("BBL_CXX") {
        Some(compiler) => PathBuf::from(compiler),
        None => env::split_paths(&path)
            .map(|dir| dir.join("g++"))
            .find(|candidate| candidate.is_file())?,
    };
    let shim = out_dir.join("babble-cxx");
    fs::create_dir_all(&shim).ok()?;
    let link = shim.join("c++");
    let _ = fs::remove_file(&link);
    std::os::unix::fs::symlink(&compiler, &link).ok()?;
    env::join_paths(std::iter::once(shim).chain(env::split_paths(&path))).ok()
}

/// Optional packages that OIIO would use if found. The crate binds none of
/// them, so the `vendored` build switches them off.
#[cfg(feature = "vendored")]
const DISABLED_PACKAGES: [&str; 20] = [
    "JXL", "libuhdr", "OpenCV", "TBB", "DCMTK", "FFmpeg", "GIF", "Libheif",
    "LibRaw", "OpenJPEG", "OpenVDB", "Ptex", "WebP", "R3DSDK", "Nuke",
    "OpenGL", "BZip2", "Qt5", "Qt6", "pybind11",
];

/// Builds the `OpenImageIO` submodule with what the crate binds (image I/O
/// for TIFF, OpenEXR, PNG and JPEG, `ImageBuf`, `ImageCache`,
/// `TextureSystem`, OCIO colour and Freetype text) and returns its install
/// prefix. No docs, tests, tools or Python. Missing required dependencies
/// (OCIO, libjpeg-turbo, ...) are built locally.
#[cfg(feature = "vendored")]
fn build_vendored_oiio() -> PathBuf {
    println!("cargo:rerun-if-changed=OpenImageIO/CMakeLists.txt");
    let mut config = cmake::Config::new("OpenImageIO");
    config
        .profile("Release")
        .define("OpenImageIO_BUILD_MISSING_DEPS", "all")
        .define("BUILD_DOCS", "OFF")
        .define("INSTALL_DOCS", "OFF")
        .define("OIIO_BUILD_TESTS", "OFF")
        .define("BUILD_TESTING", "OFF")
        .define("OIIO_BUILD_TOOLS", "OFF")
        .define("USE_PYTHON", "OFF")
        .define("USE_QT", "OFF")
        .define("USE_JXL", "OFF")
        .define("USE_R3DSDK", "OFF")
        .define("OIIO_USE_CUDA", "OFF")
        .define("STOP_ON_WARNING", "OFF");
    DISABLED_PACKAGES.iter().for_each(|package| {
        config.define(format!("ENABLE_{package}"), "OFF");
    });
    config.build()
}

/// The OIIO install prefix: `OIIO_DIST`, else the vendored build, else none
/// (the system OIIO).
fn oiio_dist() -> Option<PathBuf> {
    println!("cargo:rerun-if-env-changed=OIIO_DIST");
    if let Ok(oiio_dist) = env::var("OIIO_DIST") {
        return Some(PathBuf::from(oiio_dist));
    }
    #[cfg(feature = "vendored")]
    return Some(build_vendored_oiio());
    #[cfg(not(feature = "vendored"))]
    None
}

pub fn main() -> Result<(), Box<dyn std::error::Error>> {
    println!("cargo:rerun-if-changed=build.rs");

    let oiio_dist = oiio_dist();
    if let Some(oiio_dist) = &oiio_dist {
        let oiio_lib_path = oiio_dist.join("lib");
        println!("cargo:rustc-link-search=native={}", oiio_lib_path.display());
        // For this crate's own tests and examples; dependents set
        // `LD_LIBRARY_PATH` or their own rpath.
        #[cfg(target_os = "linux")]
        println!("cargo:rustc-link-arg=-Wl,-rpath,{}", oiio_lib_path.display());
    }

    // Do not generate anything during a `doc` build or the user told us so.
    if cfg!(doc) || env::var("OIIO_DO_NOT_GENERATE_BINDINGS").is_ok() {
        println!("cargo:rustc-link-lib=OpenImageIO");
        return Ok(());
    }

    println!("cargo:rerun-if-changed=bbl-oiio/*");

    #[cfg(target_os = "linux")]
    println!("cargo:rustc-link-arg=-lstdc++");

    if let Ok(cmake_install_prefix) = std::env::var("CMAKE_INSTALL_PREFIX") {
        println!("cargo:rustc-link-search={}/lib", cmake_install_prefix);
    }

    // OIIO itself is built by `build_vendored_oiio` with the `vendored`
    // feature.

    // We only re-generate the bindings if the environment variable
    // OIIO_REGENERATE is set.
    //println!("cargo::rustc-check-cfg=cfg(generated_bindings)");

    if std::env::var("BBL_PLUGIN_PATH").is_err() {
        error!("BBL_PLUGIN_PATH is no set");
    }

    #[cfg(unix)]
    if let Some(path) = babble_path(&PathBuf::from(env::var("OUT_DIR")?)) {
        // SAFETY: the build script is single-threaded; nothing reads the
        // environment concurrently.
        unsafe { env::set_var("PATH", path) };
    }

    let mut bindings = bbl_build::Config::new("oiio", "bbl-oiio");

    bindings.define("BBL_LANGUAGES", "rust");

    if let Some(oiio_dist) = &oiio_dist {
        bindings.define("OIIO_DIST", oiio_dist);
    }

    let bindings_path = bindings.build()?.join("build/oiio.rs");

    let destination = PathBuf::from(env::var("CARGO_MANIFEST_DIR").unwrap()).join("bindings");

    let _ = fs::create_dir_all(&destination);

    // Update the bindings file. Edition 2024 requires `unsafe extern`; older
    // `libbbl-rust` plugins emit a plain `extern "C"` block.
    let bindings = fs::read_to_string(bindings_path)?;
    let bindings = if bindings.contains("unsafe extern \"C\"") {
        bindings
    } else {
        bindings.replace("\nextern \"C\" {", "\nunsafe extern \"C\" {")
    };
    fs::write(destination.join("oiio.rs"), bindings)?;

    Ok(())
}
