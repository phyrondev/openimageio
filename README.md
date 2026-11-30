# `openimageio` – High Level Rust Wrapper for [OpenImageIO](https://github.com/AcademySoftwareFoundation/OpenImageIO)

OpenImageIO (OIIO) is a toolset for reading, writing, and manipulating image
files of any image file format relevant to VFX/animation via a format-agnostic
API with a feature set, scalability, and robustness needed for feature film
production.

The primary target audience for OIIO is VFX studios and developers of tools
such as renderers, compositors, viewers, and other image-related software you'd
find in a production pipeline.

OIIO consists of:

- Simple but powerful `ImageInput` and `ImageOutput` APIs that provide an
  abstraction for reading and writing image files of nearly any format, without
  the calling application needing to know any of the details of these file
  formats, and indeed without the calling application needing to be aware of
  which formats are available.

- A library that manages subclasses of `ImageInput` and `ImageOutput` that
  implement I/O from specific file formats, with each file format's
  implementation stored as a plug-in. Therefore, an application using OIIO's
  APIs can read and write any image file for which a plugin can be found at
  runtime.

- Plugins implementing I/O for several popular image file formats, including
  TIFF, JPEG/JFIF, JPEG XL, OpenEXR, PNG, HDR/RGBE, ICO, BMP, Targa, JPEG-2000,
  RMan Zfile, FITS, DDS, Softimage PIC, PNM, DPX, Cineon, IFF, OpenVDB, Ptex,
  Photoshop PSD, Wavefront RLA, SGI, WebP, GIF, DICOM, HEIF/HEIC/AVIF, many
  "RAW" digital camera formats, and a variety of movie formats (readable as
  individual frames). More are being developed all the time.

- An `ImageCache` class that transparently manages a cache so that it can
  access truly vast amounts of image data (tens of thousands of image files
  totaling multiple TB) very efficiently using only a tiny amount (tens of
  megabytes at most) of runtime memory.

- A `TextureSystem` class that provides filtered MIP-map texture lookups, atop
  the nice caching behavior of `ImageCache`. This is used in commercial
  renderers and has been used on many large VFX and animated films.

- `ImageBuffer` – a simple class for storing and manipulating whole images in
  memory and a collection of the most useful computations you might want to do
  involving those images, including many image processing operations.

## Example

```rust
use anyhow::Result;
use openimageio::{FromFileOptions, ImageCache, ImageBuffer, Utf8Path};

fn main() -> Result<()> {
    // Create an app-global, shared cache that will persist after this
    // instance gets dropped.
    //
    // I.e. there is only one such shared cache per process.
    let image_cache = ImageCache::shared(
        // Persist cache accross this process.
        true
    );

    // Load fg image. This is 1024×1024.
    // The `_with` variants of OIIO methods take additional parameters.
    let mut image_fg = ImageBuffer::from_file_with(
        &Utf8Path::new("assets/j0.3toD__F16_RGBA.exr"),
        &FromFileOptions {
            image_cache,
            ..Default::default()
        },
    )?;

    // Load bg image. This is 2048×1024.
    let image_bg = ImageBuffer::from_file(
        &Utf8Path::new("assets/wooden_lounge_2k__F32_RGBA.exr"),
    )?;

    // Compose fg over bg, replacing the data window of fg
    // with the result. I.e. the result will be cropped at
    // fg's original dimensions of 1024×1024.
    //
    // Note that for this variant the order of the arguments is
    // swapped. I.e. image_b
    image_bg.over(&image_fg)?;

    // Write the result.
    image_bg.write(&Utf8Path::new("fg_over_bgexr"))?;

    // Alternatively we could combine both images and get a buffer
    // with the combined data windows.
    let combined_image = ImageBuffer::from_over(image_fg, image_bg)?;

    combined_image.write(&Utf8Path::new("from_fg_over_bg.exr"))?;

    // `image_cache` gets dropped here but the shared cache still exists
    // and can be accessed by creating a new `ImageCache::shared(true)`
    // which would give access this same instance.

    Ok(())
}
```

## Features

- `algorithms` – Add a lot of useful `ImageBuffer` algorithms (enabled by default).

- `ffi` – exposes the low-level FFI bindings to OIIO.

- `vendored` – build the `OpenImageIO` git submodule (OIIO `v3.1`) instead of
  using the system OIIO. `OIIO_DIST` still takes precedence.

## Building

The FFI bindings (`openimageio-sys/bindings/oiio.rs`) and their C shim
(`openimageio-sys/bindings/oiio-c.cpp`) are generated and committed. A build
compiles the shim with a C++17 compiler and links OIIO. It does not need
`babble`.

### OpenImageIO

We build against and require OIIO `v3.x`. There are three ways to provide it:

1. The `vendored` feature builds the `openimageio-sys/OpenImageIO` git
   submodule (OIIO `v3.1`).
2. `OIIO_DIST` points at the install prefix of your own OIIO build. It takes
   precedence over `vendored`.
3. Otherwise the system OIIO is used. As of Ubuntu `25.x` the distribution
   package is still on `v2.5`, which does not work.

```shell
OIIO_DIST=$HOME/code/OpenImageIO/dist cargo test
```

### Vendored OIIO

The `vendored` feature builds the submodule with what this crate binds: TIFF,
OpenEXR, PNG and JPEG I/O, OCIO and Freetype. It switches off docs, tests,
tools, Python, Qt and the optional format libraries. Missing required
dependencies (OCIO, libjpeg-turbo, yaml-cpp, ...) are built locally. You need
`cmake` and the libraries OIIO finds on the system (on Debian/Ubuntu:
`libimath-dev libopenexr-dev libtiff-dev libpng-dev libfreetype-dev`).

```shell
git submodule update --init
cargo test --features vendored
```

The OIIO libraries are shared. This crate's own tests and examples get an
rpath to them. A crate that depends on `openimageio` must set
`LD_LIBRARY_PATH` to `<install prefix>/lib` or add its own rpath.

### Regenerating the bindings

After a change in `openimageio-sys/bbl-oiio/`, regenerate both committed files
with the `regenerate` feature. This needs
[`babble`](https://github.com/virtualritz/babble) built from source, and
`BBL_PLUGIN_PATH` set to the directory of its Rust plugin:

```shell
export BBL_PLUGIN_PATH=/usr/local/plugins/
cargo build --features regenerate
```

`babble` takes its system include list from `c++ -v`. If `c++` is a newer
clang than the libclang inside `bbl-translate`, the newer clang's headers break
the parse of libstdc++. `build.rs` therefore points `c++` at `g++` for the
binding step. Set `BBL_CXX` to choose another compiler.
