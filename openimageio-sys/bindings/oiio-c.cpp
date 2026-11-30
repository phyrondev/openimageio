
#include <OpenImageIO/imagebuf.h>
#include <Imath/half.h>
#include <OpenImageIO/paramlist.h>
#include <OpenImageIO/span.h>
#include <OpenImageIO/strongparam.h>
#include <string>
#include <OpenImageIO/color.h>
#include <OpenImageIO/deepdata.h>
#include <OpenImageIO/imagecache.h>
#include <OpenImageIO/filesystem.h>
#include <OpenImageIO/filter.h>
#include <OpenImageIO/half.h>
#include <OpenImageIO/texture.h>
#include <sys/types.h>
#include <OpenImageIO/imagebufalgo.h>
#include <OpenImageIO/ustring.h>
#include <OpenImageIO/vecparam.h>

#if defined(__GNUC__) || defined(__clang__)
#  define BBL_ALIGN(x) __attribute__ ((aligned(x)))
#elif defined(_MSC_VER)
#  define BBL_ALIGN(x) __declspec(align(x))
#else
#  error "Unknown compiler; can't define ALIGN"
#endif

#include <stddef.h>
#include <exception>
#include <thread>
#include <string>

static thread_local std::string _bbl_error_message;

// This is necessary for some type definitions in lambdas defined in binding macros
namespace bbl { namespace detail {

template <typename T> struct argument_type;
template <typename T, typename U> struct argument_type<T(U)> {
    typedef U type;
};

} }


namespace bblext {

auto DeepData_all_channeltypes(OIIO::DeepData const &_this, OIIO::TypeDesc const **types,
                      long long *num_types) -> void {
                     auto span = _this.all_channeltypes();
                     *types = span.data();
                     *num_types = span.size();
                   }
auto DeepData_all_samples(OIIO::DeepData const &_this, unsigned const **samples,
                      long long *num_types) -> void {
                     auto span = _this.all_samples();
                     *samples = span.data();
                     *num_types = span.size();
                   }
auto DeepData_all_data(OIIO::DeepData const &_this, char const **data,
                      long long *num_types) -> void {
                     auto span = _this.all_data();
                     *data = span.data();
                     *num_types = span.size();
                   }
auto DeepData_channelname(OIIO::DeepData const &dd, int c) -> char const * {
  return OIIO::c_str(dd.channelname(c));
}
auto DeepData_set_all_samples(OIIO::DeepData &dd, unsigned int const *samples,
                              unsigned long num) -> void {
  dd.set_all_samples({samples, num});
}
auto ImageBuf_WrapMode_from_string(char const *name) -> OIIO::ImageBuf::WrapMode {
                     return OIIO::ImageBuf::WrapMode_from_string(name);
                   }
bool ImageBuf_write(OIIO::ImageBuf const &buf,
                    OIIO::string_view const file_name) {
  return buf.write(file_name);
}
bool ImageBuf_write_with_spec(OIIO::ImageBuf const &buf,
                              OIIO::string_view const file_name,
                              OIIO::TypeDesc type_desc,
                              OIIO::string_view const file_format) {
  return buf.write(file_name, type_desc, file_format);
}
bool ImageBuf_get_pixels(OIIO::ImageBuf const &buf, OIIO::ROI roi,
                         OIIO::TypeDesc::BASETYPE base_type, void *result) {
  OIIO::TypeDesc type_desc = OIIO::TypeDesc(base_type, 0);

  return buf.get_pixels(roi, type_desc, result);
}
bool ImageBuf_set_pixels_f32(OIIO::ImageBuf &buf, OIIO::ROI roi,
                             OIIO::cspan<float> pixels) {
  return buf.set_pixels(roi, pixels);
}
bool ImageBuf_set_pixels_f64(OIIO::ImageBuf &buf, OIIO::ROI roi,
                             OIIO::cspan<double> pixels) {
  return buf.set_pixels(roi, pixels);
}
bool ImageBuf_set_pixels_u32(OIIO::ImageBuf &buf, OIIO::ROI roi,
                             OIIO::cspan<u_int32_t> pixels) {
  return buf.set_pixels(roi, pixels);
}
bool ImageBuf_set_pixels_u16(OIIO::ImageBuf &buf, OIIO::ROI roi,
                             OIIO::cspan<u_int16_t> pixels) {
  return buf.set_pixels(roi, pixels);
}
bool ImageBuf_set_pixels_u8(OIIO::ImageBuf &buf, OIIO::ROI roi,
                            OIIO::cspan<u_int8_t> pixels) {
  return buf.set_pixels(roi, pixels);
}
void ImageBuf_expand_roi_full(OIIO::ImageBuf &buf) {
  buf.set_roi_full(buf.roi());
}
OIIO::ImageBuf ImageBuf_from_dimensions(int width, int height, int nchannels,
                                        OIIO::TypeDesc format,
                                        OIIO::string_view color_space) {
  OIIO::ImageSpec i_s = OIIO::ImageSpec(width, height, nchannels, format);
  i_s.set_colorspace(color_space);

  OIIO::ImageBuf i_b = OIIO::ImageBuf(i_s);
  return i_b;
}
std::shared_ptr<OIIO::ImageCache>
ImageCacheSharedPtr_ctor(OIIO::ImageCache *ptr) {
  return std::shared_ptr<OIIO::ImageCache>(ptr);
}
auto ImageCache_attribute(OIIO::ImageCache &_this, char const *name,
                      OIIO::TypeDesc type, void const *data) -> bool {
                     return _this.attribute(name, type, data);
                   }
auto ImageCache_getattribute(OIIO::ImageCache const &_this, char const *name,
                      OIIO::TypeDesc type, void *data) -> bool {
                     return _this.getattribute(name, type, data);
                   }
auto ImageInput_open_with_ioproxy(char const *filename, OIIO::ImageSpec const *spec,
                      OIIO::Filesystem::IOProxy *ioproxy)
                       -> OIIO::ImageInput::unique_ptr {
                     return OIIO::ImageInput::open(filename, spec, ioproxy);
                   }
auto ImageInput_open(OIIO::ImageInput &_this, char const *filename,
                      OIIO::ImageSpec &spec) -> bool {
                     return _this.open(filename, spec);
                   }
auto ImageInput_open_with_config(OIIO::ImageInput &_this, char const *filename,
                OIIO::ImageSpec &spec, OIIO::ImageSpec const &config) -> bool {
               return _this.open(filename, spec, config);
             }
auto ImageInput_create_with_ioproxy(char const *filename, bool doopen,
                OIIO::ImageSpec const *config,
                OIIO::Filesystem::IOProxy *ioproxy,
                char const *plugin_searchpath) -> OIIO::ImageInput::unique_ptr {
               return OIIO::ImageInput::create(filename, doopen, config,
                                               ioproxy, plugin_searchpath);
             }
auto ImageInput_supports(OIIO::ImageInput const &_this, char const *feature)
                       -> int { return _this.supports(feature); }
auto ImageInput_valid_file(OIIO::ImageInput const &_this, char const *filename)
                       -> bool { return _this.valid_file(filename); }
auto ImageOutput_create(char const *filename, OIIO::Filesystem::IOProxy *ioproxy,
                      char const *plugin_searchpath)
                       -> OIIO::ImageOutput::unique_ptr {
                     return OIIO::ImageOutput::create(filename, ioproxy,
                                                      plugin_searchpath);
                   }
auto ImageOutput_supports(OIIO::ImageOutput const &_this, char const *feature)
                       -> int { return _this.supports(feature); }
auto ImageOutput_open(OIIO::ImageOutput &_this, char const *filename,
                      OIIO::ImageSpec const &spec,
                      OIIO::ImageOutput::OpenMode openmode) -> bool {
                     return _this.open(filename, spec, openmode);
                   }
auto ImageOutput_open_multi_subimage(OIIO::ImageOutput &_this, char const *filename,
                      int num_subimages, OIIO::ImageSpec const *specs) -> bool {
                     return _this.open(filename, num_subimages, specs);
                   }
auto ImageSpec_set_format_with_typename(OIIO::ImageSpec &_this, char const *fmt) -> void {
                     _this.set_format(fmt);
                   }
auto ImageSpec_attribute(OIIO::ImageSpec &_this, char const *name,
                      OIIO::TypeDesc type, void const *data) -> void {
                     _this.attribute(name, type, data);
                   }
auto ImageSpec_erase_attribute(OIIO::ImageSpec &_this, char const *name,
                      OIIO::TypeDesc search_type, bool casesensitive) -> void {
                     _this.erase_attribute(name, search_type, casesensitive);
                   }
auto ImageSpec_find_attribute(OIIO::ImageSpec &_this, char const *name, OIIO::TypeDesc type,
                bool casesensitive) -> OIIO::ParamValue * {
               return _this.find_attribute(name, type, casesensitive);
             }
auto ImageSpec_find_attribute_const(OIIO::ImageSpec const &_this, char const *name,
                      OIIO::TypeDesc type,
                      bool casesensitive) -> OIIO::ParamValue const * {
                     return _this.find_attribute(name, type, casesensitive);
                   }
auto ImageSpec_getattributetype(OIIO::ImageSpec const &_this, char const *name,
                      bool casesensitive) -> OIIO::TypeDesc {
                     return _this.getattributetype(name, casesensitive);
                   }
auto ImageSpec_getattribute(OIIO::ImageSpec const &_this, char const *name,
             OIIO::TypeDesc type, void *value, bool casesensitive) -> bool {
            return _this.getattribute(name, type, value, casesensitive);
          }
auto ImageSpec_decode_compression_metadata(OIIO::ImageSpec const &_this, char const *name, int defaultqual,
             char const **compression, long long *compression_len,
             int *compression_quality) -> void {
            auto result = _this.decode_compression_metadata(name, defaultqual);
            *compression = OIIO::c_str(result.first);
            *compression_len = result.first.size();
            *compression_quality = result.second;
          }
auto ImageSpec_channel_name(OIIO::ImageSpec const &_this, int chan, char const **name,
                      long long *len) -> void {
                     auto sv = _this.channel_name(chan);
                     *name = OIIO::c_str(sv);
                     *len = sv.size();
                   }
auto ImageSpec_channelindex(OIIO::ImageSpec const &_this, char const *name) -> int {
                     return _this.channelindex(name);
                   }
int ImageSpec_get_x(OIIO::ImageSpec const &self) { return self.x; }
void ImageSpec_set_x(OIIO::ImageSpec &self, int value) { self.x = value; }
int ImageSpec_get_y(OIIO::ImageSpec const &self) { return self.y; }
void ImageSpec_set_y(OIIO::ImageSpec &self, int value) { self.y = value; }
int ImageSpec_get_z(OIIO::ImageSpec const &self) { return self.z; }
void ImageSpec_set_z(OIIO::ImageSpec &self, int value) { self.z = value; }
int ImageSpec_get_width(OIIO::ImageSpec const &self) { return self.width; }
void ImageSpec_set_width(OIIO::ImageSpec &self, int value) {
  self.width = value;
}
int ImageSpec_get_height(OIIO::ImageSpec const &self) { return self.height; }
void ImageSpec_set_height(OIIO::ImageSpec &self, int value) {
  self.height = value;
}
int ImageSpec_get_depth(OIIO::ImageSpec const &self) { return self.depth; }
void ImageSpec_set_depth(OIIO::ImageSpec &self, int value) {
  self.depth = value;
}
int ImageSpec_get_full_x(OIIO::ImageSpec const &self) { return self.full_x; }
void ImageSpec_set_full_x(OIIO::ImageSpec &self, int value) {
  self.full_x = value;
}
int ImageSpec_get_full_y(OIIO::ImageSpec const &self) { return self.full_y; }
void ImageSpec_set_full_y(OIIO::ImageSpec &self, int value) {
  self.full_y = value;
}
int ImageSpec_get_full_z(OIIO::ImageSpec const &self) { return self.full_z; }
void ImageSpec_set_full_z(OIIO::ImageSpec &self, int value) {
  self.full_z = value;
}
int ImageSpec_get_full_width(OIIO::ImageSpec const &self) {
  return self.full_width;
}
void ImageSpec_set_full_width(OIIO::ImageSpec &self, int value) {
  self.full_width = value;
}
int ImageSpec_get_full_height(OIIO::ImageSpec const &self) {
  return self.full_height;
}
void ImageSpec_set_full_height(OIIO::ImageSpec &self, int value) {
  self.full_height = value;
}
int ImageSpec_get_full_depth(OIIO::ImageSpec const &self) {
  return self.full_depth;
}
void ImageSpec_set_full_depth(OIIO::ImageSpec &self, int value) {
  self.full_depth = value;
}
int ImageSpec_get_tile_width(OIIO::ImageSpec const &self) {
  return self.tile_width;
}
void ImageSpec_set_tile_width(OIIO::ImageSpec &self, int value) {
  self.tile_width = value;
}
int ImageSpec_get_tile_height(OIIO::ImageSpec const &self) {
  return self.tile_height;
}
void ImageSpec_set_tile_height(OIIO::ImageSpec &self, int value) {
  self.tile_height = value;
}
int ImageSpec_get_tile_depth(OIIO::ImageSpec const &self) {
  return self.tile_depth;
}
void ImageSpec_set_tile_depth(OIIO::ImageSpec &self, int value) {
  self.tile_depth = value;
}
int ImageSpec_get_nchannels(OIIO::ImageSpec const &self) {
  return self.nchannels;
}
void ImageSpec_set_nchannels(OIIO::ImageSpec &self, int value) {
  self.nchannels = value;
}
unsigned char ImageSpec_get_format_basetype(OIIO::ImageSpec const &self) {
  return self.format.basetype;
}
void ImageSpec_set_format_basetype(OIIO::ImageSpec &self, unsigned char value) {
  self.format.basetype = value;
}
void ImageSpec_set_channelformats(OIIO::ImageSpec &self,
                                  std::vector<OIIO::TypeDesc> value) {
  self.channelformats = value;
}
int ImageSpec_get_alpha_channel(OIIO::ImageSpec const &self) {
  return self.alpha_channel;
}
void ImageSpec_set_alpha_channel(OIIO::ImageSpec &self, int value) {
  self.alpha_channel = value;
}
int ImageSpec_get_z_channel(OIIO::ImageSpec const &self) {

  return self.z_channel;
}
void ImageSpec_set_z_channel(OIIO::ImageSpec &self, int value) {
  self.z_channel = value;
}
bool ImageSpec_get_deep(OIIO::ImageSpec const &self) { return self.deep; }
void ImageSpec_set_deep(OIIO::ImageSpec &self, bool value) {
  self.deep = value;
}
void ImageSpec_clear_and_reserve_channelformats(OIIO::ImageSpec &self,
                                                size_t size) {
  self.channelformats.clear();
  self.channelformats.reserve(size);
}
void ImageSpec_push_channelformat(OIIO::ImageSpec &self, OIIO::TypeDesc value) {
  self.channelformats.push_back(value);
  self.nchannels = self.channelformats.size();
}
void ImageSpec_clear_and_reserve_channelnames(OIIO::ImageSpec &self,
                                              size_t size) {
  self.channelnames.clear();
  self.channelnames.reserve(size);
}
void ImageSpec_push_channelname(OIIO::ImageSpec &self,
                                std::string const &value) {
  self.channelnames.push_back(value);
}
std::vector<std::string> const &
ImageSpec_get_channelnames(OIIO::ImageSpec const &self) {
  return self.channelnames;
}
OIIO::ParamValue ParamValue_ctor(const OIIO::ustring &name, OIIO::TypeDesc type,
                                 int nvalues, OIIO::ParamValue::Interp interp,
                                 const void *value, bool copy) {
  return OIIO::ParamValue(name, type, nvalues, interp, value,
                          OIIO::ParamValue::Copy(copy));
}
auto ParamValueList_find(OIIO::ParamValueList &_this, char const *name,
                      OIIO::TypeDesc type,
                      bool casesensitive) -> OIIO::ParamValue * {
                     return _this.find_pv(name, type, casesensitive);
                   }
auto ParamValueList_find_const(OIIO::ParamValueList const &_this, char const *name,
                      OIIO::TypeDesc type,
                      bool casesensitive) -> OIIO::ParamValue const * {
                     return _this.find_pv(name, type, casesensitive);
                   }
auto ParamValueList_get_int(OIIO::ParamValueList const &_this, char const *name,
                      int defaultval, bool casesensitive, bool convert) -> int {
                     return _this.get_int(name, defaultval, casesensitive,
                                          convert);
                   }
auto ParamValueList_get_float(OIIO::ParamValueList const &_this, char const *name,
             float defaultval, bool casesensitive, bool convert) -> float {
            return _this.get_float(name, defaultval, casesensitive, convert);
          }
auto ParamValueList_get_string(OIIO::ParamValueList const &_this, char const *name,
                      char const *defaultval, bool casesensitive, bool convert,
                      char const **result, long long *len) -> void {
                     auto sv = _this.get_string(name, defaultval, casesensitive,
                                                convert);
                     *result = OIIO::c_str(sv);
                     *len = sv.size();
                   }
auto ParamValueList_remove(OIIO::ParamValueList &_this, char const *name,
                      OIIO::TypeDesc type, bool casesensitive) -> void {
                     _this.remove(name, type, casesensitive);
                   }
auto ParamValueList_contains(OIIO::ParamValueList &_this, char const *name,
                      OIIO::TypeDesc type, bool casesensitive) -> bool {
                     return _this.contains(name, type, casesensitive);
                   }
auto ParamValueList_attribute(OIIO::ParamValueList &_this, char const *name,
                      OIIO::TypeDesc type, int nvalues, void const *data)
                       -> void { _this.attribute(name, type, nvalues, data); }
auto ParamValueList_getattributetype(OIIO::ParamValueList const &_this, char const *name,
                      bool casesensitive) -> OIIO::TypeDesc {
                     return _this.getattributetype(name, casesensitive);
                   }
auto ParamValueList_getattribute(OIIO::ParamValueList const &_this, char const *name,
                OIIO::TypeDesc type, void *value, bool casesensitive) -> bool {
               return _this.getattribute(name, type, value, casesensitive);
             }
std::shared_ptr<OIIO::TextureSystem>
TextureSystem_create(bool shared,
                     std::shared_ptr<OIIO::ImageCache> *image_cache) {
  return OIIO::TextureSystem::create(
      shared, image_cache ? *image_cache : std::shared_ptr<OIIO::ImageCache>());
}
OIIO::TextureSystem::TextureHandle *
TextureSystem_texture_handle(std::shared_ptr<OIIO::TextureSystem> self,
                             OIIO::ustring file_name,
                             OIIO::TextureSystem::Perthread *per_thread) {
  return self->get_texture_handle(file_name, per_thread);
}
bool TextureSystem_texture(std::shared_ptr<OIIO::TextureSystem> self,
                           OIIO::TextureSystem::TextureHandle *texture_handle,
                           OIIO::TextureSystem::Perthread *per_thread,
                           OIIO::TextureOpt &options, float s, float t,
                           float ds_dx, float dt_dx, float ds_dy, float dt_dy,
                           int channel_count, float *result, float *d_result_ds,
                           float *d_result_dt) {
  return self->texture(texture_handle, per_thread, options, s, t, ds_dx, dt_dx,
                       ds_dy, dt_dy, channel_count, result, d_result_ds,
                       d_result_dt);
}
bool TextureSystem_texture_multi(
    std::shared_ptr<OIIO::TextureSystem> self,
    OIIO::TextureSystem::TextureHandle *texture_handle,
    OIIO::TextureSystem::Perthread *per_thread, OIIO::TextureOptBatch &options,
    OIIO::Tex::RunMask mask, const float *s, const float *t, const float *ds_dx,
    const float *dt_dx, const float *ds_dy, const float *dt_dy,
    int channel_count, float *result, float *d_result_ds, float *d_result_dt) {
  return self->texture(texture_handle, per_thread, options, mask, s, t, ds_dx,
                       dt_dx, ds_dy, dt_dy, channel_count, result, d_result_ds,
                       d_result_dt);
}
OIIO::TextureOpt *TextureSystem_make_texture_options(
    int first_channel, int sub_image, const char *sub_image_name,
    OIIO::Tex::Wrap s_wrap, OIIO::Tex::Wrap t_wrap, OIIO::Tex::MipMode mip_mode,
    OIIO::Tex::InterpMode interpolation_mode, int anisotropic_samples,
    bool conservative_filter, float s_blur, float t_blur, float s_width,
    float t_width, float fill, float *missing_color, float random,
    OIIO::Tex::Wrap r_wrap, float r_blur, float r_width) {
  // A heap object: the Rust side sees `TextureOpt` as an opaque type and
  // frees it with `oiio_TextureOpt_v2_dtor`. The old `dest = new ...` only
  // reassigned a local pointer, so the options never reached the lookup.
  auto *dest = new OIIO::TextureOpt();

  dest->firstchannel = first_channel;
  dest->subimage = sub_image;
  dest->subimagename = OIIO::ustring(sub_image_name);
  dest->swrap = s_wrap;
  dest->twrap = t_wrap;
  dest->mipmode = mip_mode;
  dest->interpmode = interpolation_mode;
  dest->anisotropic = anisotropic_samples;
  dest->conservative_filter = conservative_filter;
  dest->sblur = s_blur;
  dest->tblur = t_blur;
  dest->swidth = s_width;
  dest->twidth = t_width;
  dest->fill = fill;
  dest->missingcolor = missing_color;
  dest->rnd = random;
  dest->rwrap = r_wrap;
  dest->rblur = r_blur;
  dest->rwidth = r_width;
  return dest;
}
OIIO::TextureOptBatch *TextureSystem_make_texture_batch_options(
    int first_channel, int sub_image, const char *sub_image_name,
    OIIO::Tex::Wrap s_wrap, OIIO::Tex::Wrap t_wrap, OIIO::Tex::MipMode mip_mode,
    OIIO::Tex::InterpMode interpolation_mode, int anisotropic_samples,
    bool conservative_filter, float *s_blur, float *t_blur, float *s_width,
    float *t_width, float fill, float *missing_color, float *random,
    OIIO::Tex::Wrap r_wrap, float *r_blur, float *r_width) {
  // A heap object, freed with `oiio_TextureOptBatch_v1_dtor`.
  auto *dest = new OIIO::TextureOptBatch();

  dest->firstchannel = first_channel;
  dest->subimage = sub_image;
  dest->subimagename = OIIO::ustring(sub_image_name);
  dest->swrap = int(s_wrap);
  dest->twrap = int(t_wrap);
  dest->mipmode = int(mip_mode);
  dest->interpmode = int(interpolation_mode);
  dest->anisotropic = anisotropic_samples;
  dest->conservative_filter = conservative_filter;
  memcpy(dest->sblur, s_blur, sizeof(float) * OIIO::Tex::BatchWidth);
  memcpy(dest->tblur, t_blur, sizeof(float) * OIIO::Tex::BatchWidth);
  memcpy(dest->swidth, s_width, sizeof(float) * OIIO::Tex::BatchWidth);
  memcpy(dest->twidth, t_width, sizeof(float) * OIIO::Tex::BatchWidth);
  dest->fill = fill;
  dest->missingcolor = missing_color;
  memcpy(dest->rnd, random, sizeof(float) * OIIO::Tex::BatchWidth);
  dest->rwrap = int(r_wrap);
  memcpy(dest->rblur, r_blur, sizeof(float) * OIIO::Tex::BatchWidth);
  memcpy(dest->rwidth, r_width, sizeof(float) * OIIO::Tex::BatchWidth);
  return dest;
}
auto TypeDesc_fromstring(OIIO::TypeDesc &_this, char const *typestring) -> size_t {
                     return _this.fromstring(typestring);
                   }
}

using oiio_Mode = unsigned int;
using oiio_IBStorage = unsigned int;
using oiio_WrapMode = unsigned int;
using oiio_InitializePixels = int;
using oiio_TextAlignX = int;
using oiio_TextAlignY = int;
using oiio_OpenMode = unsigned int;
using oiio_SerialFormat = unsigned int;
using oiio_SerialVerbose = unsigned int;
using oiio_Interp = unsigned int;
using oiio_Wrap = uint8_t;
using oiio_MipMode = uint8_t;
using oiio_InterpMode = uint8_t;
using oiio_AGGREGATE = unsigned int;
using oiio_BASETYPE = unsigned int;
using oiio_VECSEMANTICS = unsigned int;

using oiio_Half_t = Imath::half;
using oiio_ParamValueSpan_t = OIIO::ParamValueSpan;
using oiio_CspanF16_t = OIIO::cspan<half>;
using oiio_CspanF32_t = OIIO::cspan<float>;
using oiio_CspanF64_t = OIIO::cspan<double>;
using oiio_CspanU63_t = OIIO::cspan<u_int64_t>;
using oiio_CspanU32_t = OIIO::cspan<u_int32_t>;
using oiio_CspanI32_t = OIIO::cspan<int32_t>;
using oiio_CspanU16_t = OIIO::cspan<u_int16_t>;
using oiio_CspanU8_t = OIIO::cspan<u_int8_t>;
using oiio_CspanString_t = OIIO::cspan<std::string>;
using oiio_String_t = std::string;
using oiio_StringView_t = OIIO::string_view;
using oiio_ColorConfig_t = OIIO::ColorConfig;
using oiio_DeepData_t = OIIO::DeepData;
using oiio_PointerVector_t = std::vector<void *>;
using oiio_IOFile_t = OIIO::Filesystem::IOFile;
using oiio_Filter2D_t = OIIO::Filter2D;
using oiio_ImageBuf_t = OIIO::ImageBuf;
using oiio_ImageBufSharedPtr_t = std::shared_ptr<OIIO::ImageBuf>;
using oiio_IteratorBase_t = OIIO::ImageBuf::IteratorBase;
using oiio_Iterator_t = OIIO::ImageBuf::Iterator<float, float>;
using oiio_CompareResults_t = OIIO::ImageBufAlgo::CompareResults;
struct BBL_ALIGN(8) oiio_CompareResults_t_bbl_size_check {
    double meanerror;
    double rms_error;
    double PSNR;
    double maxerror;
    int maxx;
    int maxy;
    int maxz;
    int maxc;
    uint64_t nwarn;
    uint64_t nfail;
    bool error;
};
static_assert(sizeof(oiio_CompareResults_t_bbl_size_check) == sizeof(OIIO::ImageBufAlgo::CompareResults), "size of value type does not match");
static_assert(alignof(oiio_CompareResults_t_bbl_size_check) == alignof(OIIO::ImageBufAlgo::CompareResults), "align of value type does not match");

using oiio_ImageCacheSharedPtr_t = std::shared_ptr<OIIO::ImageCache>;
using oiio_ImageCache_t = OIIO::ImageCache;
using oiio_ImageCachePerThreadInfo_t = OIIO::ImageCache::Perthread;
using oiio_ImageCacheFile_t = OIIO::ImageCache::ImageHandle;
using oiio_ImageCacheTile_t = OIIO::ImageCache::Tile;
using oiio_ROI_t = OIIO::ROI;
struct BBL_ALIGN(4) oiio_ROI_t_bbl_size_check {
    int xbegin;
    int xend;
    int ybegin;
    int yend;
    int zbegin;
    int zend;
    int chbegin;
    int chend;
};
static_assert(sizeof(oiio_ROI_t_bbl_size_check) == sizeof(OIIO::ROI), "size of value type does not match");
static_assert(alignof(oiio_ROI_t_bbl_size_check) == alignof(OIIO::ROI), "align of value type does not match");

using oiio_ImageInputPtr_t = OIIO::ImageInput::unique_ptr;
using oiio_ImageInput_t = OIIO::ImageInput;
using oiio_ImageOutputPtr_t = OIIO::ImageOutput::unique_ptr;
using oiio_ImageOutput_t = OIIO::ImageOutput;
using oiio_IOProxy_t = OIIO::Filesystem::IOProxy;
using oiio_ImageSpec_t = OIIO::ImageSpec;
using oiio_ParamValue_t = OIIO::ParamValue;
using oiio_ParamValueList_t = OIIO::ParamValueList;
using oiio_TextureSystemSharedPtr_t = std::shared_ptr<OIIO::TextureSystem>;
using oiio_TextureSystem_t = OIIO::TextureSystem;
using oiio_Perthread_t = OIIO::TextureSystem::Perthread;
using oiio_TextureOpt_v2_t = OIIO::TextureOpt;
using oiio_TextureOptBatch_v1_t = OIIO::TextureOptBatch;
using oiio_TextureHandle_t = OIIO::TextureSystem::TextureHandle;
using oiio_TypeDesc_t = OIIO::TypeDesc;
struct BBL_ALIGN(4) oiio_TypeDesc_t_bbl_size_check {
    unsigned char basetype;
    unsigned char aggregate;
    unsigned char vecsemantics;
    unsigned char reserved;
    int arraylen;
};
static_assert(sizeof(oiio_TypeDesc_t_bbl_size_check) == sizeof(OIIO::TypeDesc), "size of value type does not match");
static_assert(alignof(oiio_TypeDesc_t_bbl_size_check) == alignof(OIIO::TypeDesc), "align of value type does not match");

using oiio_VecTypeDesc_t = std::vector<OIIO::TypeDesc>;
using oiio_ustring_t = OIIO::ustring;
using oiio_oiio_M33fParam_t_t = OIIO::M33fParam;

extern "C" {
int oiio_Half_dtor(oiio_Half_t* _this) {
    delete _this;
    return 0;
}

int oiio_ParamValueSpan_ctor(oiio_ParamValueList_t const* list, oiio_ParamValueSpan_t** _result) {
    try {
        *_result = new OIIO::ParamValueSpan(*list);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueSpan_dtor(oiio_ParamValueSpan_t* _this) {
    delete _this;
    return 0;
}

int oiio_CspanF16_ctor(oiio_Half_t* data, unsigned long size, oiio_CspanF16_t** _result) {
    *_result = new OIIO::cspan<half>(data, size);
    return 0;
}

int oiio_CspanF16_dtor(oiio_CspanF16_t* _this) {
    delete _this;
    return 0;
}

int oiio_CspanF32_ctor(float* data, unsigned long size, oiio_CspanF32_t** _result) {
    *_result = new OIIO::cspan<float>(data, size);
    return 0;
}

int oiio_CspanF32_dtor(oiio_CspanF32_t* _this) {
    delete _this;
    return 0;
}

int oiio_CspanF64_ctor(double* data, unsigned long size, oiio_CspanF64_t** _result) {
    *_result = new OIIO::cspan<double>(data, size);
    return 0;
}

int oiio_CspanF64_dtor(oiio_CspanF64_t* _this) {
    delete _this;
    return 0;
}

int oiio_CspanU63_ctor(unsigned long* data, unsigned long size, oiio_CspanU63_t** _result) {
    *_result = new OIIO::cspan<u_int64_t>(data, size);
    return 0;
}

int oiio_CspanU63_dtor(oiio_CspanU63_t* _this) {
    delete _this;
    return 0;
}

int oiio_CspanU32_ctor(unsigned int* data, unsigned long size, oiio_CspanU32_t** _result) {
    *_result = new OIIO::cspan<u_int32_t>(data, size);
    return 0;
}

int oiio_CspanU32_dtor(oiio_CspanU32_t* _this) {
    delete _this;
    return 0;
}

int oiio_CspanI32_ctor(int* data, unsigned long size, oiio_CspanI32_t** _result) {
    *_result = new OIIO::cspan<int32_t>(data, size);
    return 0;
}

int oiio_CspanI32_dtor(oiio_CspanI32_t* _this) {
    delete _this;
    return 0;
}

int oiio_CspanU16_ctor(unsigned short* data, unsigned long size, oiio_CspanU16_t** _result) {
    *_result = new OIIO::cspan<u_int16_t>(data, size);
    return 0;
}

int oiio_CspanU16_dtor(oiio_CspanU16_t* _this) {
    delete _this;
    return 0;
}

int oiio_CspanU8_ctor(unsigned char* data, unsigned long size, oiio_CspanU8_t** _result) {
    *_result = new OIIO::cspan<u_int8_t>(data, size);
    return 0;
}

int oiio_CspanU8_dtor(oiio_CspanU8_t* _this) {
    delete _this;
    return 0;
}

int oiio_CspanString_ctor(oiio_String_t* data, unsigned long size, oiio_CspanString_t** _result) {
    *_result = new OIIO::cspan<std::string>(data, size);
    return 0;
}

int oiio_CspanString_default(oiio_CspanString_t** _result) {
    *_result = new OIIO::cspan<std::string>();
    return 0;
}

int oiio_CspanString_dtor(oiio_CspanString_t* _this) {
    delete _this;
    return 0;
}

int oiio_String_c_str(oiio_String_t const* _this, char const** _result) {
    *_result = _this->c_str();
    return 0;
}

int oiio_String_data(oiio_String_t const* _this, char const** _result) {
    *_result = _this->data();
    return 0;
}

int oiio_String_empty(oiio_String_t const* _this, bool* _result) {
    *_result = _this->empty();
    return 0;
}

int oiio_String_size(oiio_String_t const* _this, unsigned long* _result) {
    *_result = _this->size();
    return 0;
}

int oiio_String_length(oiio_String_t const* _this, unsigned long* _result) {
    *_result = _this->length();
    return 0;
}

int oiio_String_ctor_default(oiio_String_t** _result) {
    *_result = new std::string();
    return 0;
}

int oiio_String_ctor(char const* s, unsigned long count, oiio_String_t** _result) {
    try {
        *_result = new std::string(s, count);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_String_dtor(oiio_String_t* _this) {
    delete _this;
    return 0;
}

int oiio_StringView_data(oiio_StringView_t const* _this, char const** _result) {
    *_result = _this->data();
    return 0;
}

int oiio_StringView_size(oiio_StringView_t const* _this, size_t* _result) {
    *_result = _this->size();
    return 0;
}

int oiio_StringView_empty(oiio_StringView_t const* _this, bool* _result) {
    *_result = _this->empty();
    return 0;
}

int oiio_StringView_length(oiio_StringView_t const* _this, size_t* _result) {
    *_result = _this->length();
    return 0;
}

int oiio_StringView_default(oiio_StringView_t** _result) {
    *_result = new OIIO::string_view();
    return 0;
}

int oiio_StringView_ctor(char const* s, unsigned long count, oiio_StringView_t** _result) {
    *_result = new OIIO::string_view(s, count);
    return 0;
}

int oiio_StringView_dtor(oiio_StringView_t* _this) {
    delete _this;
    return 0;
}

int oiio_ColorConfig_has_error(oiio_ColorConfig_t const* _this, bool* _result) {
    try {
        *_result = _this->has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ColorConfig_geterror(oiio_ColorConfig_t const* _this, bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ColorConfig_default(oiio_ColorConfig_t** _result) {
    try {
        *_result = new OIIO::ColorConfig();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ColorConfig_ctor(oiio_StringView_t* file_name, oiio_ColorConfig_t** _result) {
    try {
        *_result = new OIIO::ColorConfig(*file_name);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ColorConfig_dtor(oiio_ColorConfig_t* _this) {
    delete _this;
    return 0;
}

int oiio_DeepData_op_assign(oiio_DeepData_t* _this, oiio_DeepData_t const* d, oiio_DeepData_t const** _result) {
    try {
        *_result = &_this->operator=(*d);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_clear(oiio_DeepData_t* _this) {
    try {
        _this->clear();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_free(oiio_DeepData_t* _this) {
    try {
        _this->free();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_init_with_imagespec(oiio_DeepData_t* _this, oiio_ImageSpec_t const* spec) {
    try {
        _this->init(*spec);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_initialized(oiio_DeepData_t const* _this, bool* _result) {
    try {
        *_result = _this->initialized();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_allocated(oiio_DeepData_t const* _this, bool* _result) {
    try {
        *_result = _this->allocated();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_pixels(oiio_DeepData_t const* _this, int64_t* _result) {
    try {
        *_result = _this->pixels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_channels(oiio_DeepData_t const* _this, int* _result) {
    try {
        *_result = _this->channels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_Z_channel(oiio_DeepData_t const* _this, int* _result) {
    try {
        *_result = _this->Z_channel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_Zback_channel(oiio_DeepData_t const* _this, int* _result) {
    try {
        *_result = _this->Zback_channel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_A_channel(oiio_DeepData_t const* _this, int* _result) {
    try {
        *_result = _this->A_channel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_AR_channel(oiio_DeepData_t const* _this, int* _result) {
    try {
        *_result = _this->AR_channel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_AG_channel(oiio_DeepData_t const* _this, int* _result) {
    try {
        *_result = _this->AG_channel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_AB_channel(oiio_DeepData_t const* _this, int* _result) {
    try {
        *_result = _this->AB_channel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_channeltype(oiio_DeepData_t const* _this, int c, oiio_TypeDesc_t* _result) {
    try {
        *_result = _this->channeltype(c);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_channelsize(oiio_DeepData_t const* _this, int c, size_t* _result) {
    try {
        *_result = _this->channelsize(c);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_samplesize(oiio_DeepData_t const* _this, size_t* _result) {
    try {
        *_result = _this->samplesize();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_same_channeltypes(oiio_DeepData_t const* _this, oiio_DeepData_t const* other, bool* _result) {
    try {
        *_result = _this->same_channeltypes(*other);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_samples(oiio_DeepData_t const* _this, int64_t pixel, int* _result) {
    try {
        *_result = _this->samples(pixel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_set_samples(oiio_DeepData_t* _this, int64_t pixel, int samps) {
    try {
        _this->set_samples(pixel, samps);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_set_capacity(oiio_DeepData_t* _this, int64_t pixel, int samps) {
    try {
        _this->set_capacity(pixel, samps);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_capacity(oiio_DeepData_t const* _this, int64_t pixel, int* _result) {
    try {
        *_result = _this->capacity(pixel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_insert_samples(oiio_DeepData_t* _this, int64_t pixel, int samplepos, int n) {
    try {
        _this->insert_samples(pixel, samplepos, n);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_erase_samples(oiio_DeepData_t* _this, int64_t pixel, int samplepos, int n) {
    try {
        _this->erase_samples(pixel, samplepos, n);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_deep_value(oiio_DeepData_t const* _this, int64_t pixel, int channel, int sample, float* _result) {
    try {
        *_result = _this->deep_value(pixel, channel, sample);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_deep_value_uint(oiio_DeepData_t const* _this, int64_t pixel, int channel, int sample, uint32_t* _result) {
    try {
        *_result = _this->deep_value_uint(pixel, channel, sample);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_set_deep_value_00(oiio_DeepData_t* _this, int64_t pixel, int channel, int sample, float value) {
    try {
        _this->set_deep_value(pixel, channel, sample, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_set_deep_value_01(oiio_DeepData_t* _this, int64_t pixel, int channel, int sample, uint32_t value) {
    try {
        _this->set_deep_value(pixel, channel, sample, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_data_ptr_00(oiio_DeepData_t* _this, int64_t pixel, int channel, int sample, void** _result) {
    try {
        *_result = _this->data_ptr(pixel, channel, sample);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_data_ptr_01(oiio_DeepData_t const* _this, int64_t pixel, int channel, int sample, void const** _result) {
    try {
        *_result = _this->data_ptr(pixel, channel, sample);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_get_pointers(oiio_DeepData_t const* _this, oiio_PointerVector_t* pointers) {
    try {
        _this->get_pointers(*pointers);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_copy_deep_sample(oiio_DeepData_t* _this, int64_t pixel, int sample, oiio_DeepData_t const* src, int64_t srcpixel, int srcsample, bool* _result) {
    try {
        *_result = _this->copy_deep_sample(pixel, sample, *src, srcpixel, srcsample);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_copy_deep_pixel(oiio_DeepData_t* _this, int64_t pixel, oiio_DeepData_t const* src, int64_t srcpixel, bool* _result) {
    try {
        *_result = _this->copy_deep_pixel(pixel, *src, srcpixel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_split(oiio_DeepData_t* _this, int64_t pixel, float depth, bool* _result) {
    try {
        *_result = _this->split(pixel, depth);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_sort(oiio_DeepData_t* _this, int64_t pixel) {
    try {
        _this->sort(pixel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_merge_overlaps(oiio_DeepData_t* _this, int64_t pixel) {
    try {
        _this->merge_overlaps(pixel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_merge_deep_pixels(oiio_DeepData_t* _this, int64_t pixel, oiio_DeepData_t const* src, int srcpixel) {
    try {
        _this->merge_deep_pixels(pixel, *src, srcpixel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_opaque_z(oiio_DeepData_t const* _this, int64_t pixel, float* _result) {
    try {
        *_result = _this->opaque_z(pixel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_occlusion_cull(oiio_DeepData_t* _this, int64_t pixel) {
    try {
        _this->occlusion_cull(pixel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_default(oiio_DeepData_t** _result) {
    try {
        *_result = new OIIO::DeepData();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_ctor_01(oiio_ImageSpec_t const* spec, oiio_DeepData_t** _result) {
    try {
        *_result = new OIIO::DeepData(*spec);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_dtor(oiio_DeepData_t* _this) {
    delete _this;
    return 0;
}

int oiio_PointerVector_dtor(oiio_PointerVector_t* _this) {
    delete _this;
    return 0;
}

int oiio_IOFile_ctor(oiio_StringView_t* file_name, unsigned int mode, oiio_IOFile_t** _result) {
    try {
        *_result = new OIIO::Filesystem::IOFile(*file_name, static_cast<OIIO::Filesystem::IOProxy::Mode>(mode));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IOFile_dtor(oiio_IOFile_t* _this) {
    delete _this;
    return 0;
}

int oiio_Filter2D_create(oiio_StringView_t* filtername, float width, float height, oiio_Filter2D_t** _result) {
    try {
        *_result = OIIO::Filter2D::create(*filtername, width, height);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Filter2D_destroy(oiio_Filter2D_t* filt) {
    try {
        OIIO::Filter2D::destroy(filt);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Filter2D_width(oiio_Filter2D_t const* _this, float* _result) {
    try {
        *_result = _this->width();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Filter2D_height(oiio_Filter2D_t const* _this, float* _result) {
    try {
        *_result = _this->height();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Filter2D_dtor(oiio_Filter2D_t* _this) {
    delete _this;
    return 0;
}

int oiio_ImageBuf_clear(oiio_ImageBuf_t* _this) {
    try {
        _this->clear();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_reset_00(oiio_ImageBuf_t* _this) {
    try {
        _this->reset();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_reset_03(oiio_ImageBuf_t* _this, oiio_ImageSpec_t const* spec, int zero) {
    try {
        _this->reset(*spec, static_cast<OIIO::InitializePixels>(zero));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_reset_05(oiio_ImageBuf_t* _this, oiio_ImageSpec_t const* spec, void* buffer, int64_t xstride, int64_t ystride, int64_t zstride) {
    try {
        _this->reset(*spec, buffer, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_make_writable(oiio_ImageBuf_t* _this, bool keep_cache_type, bool* _result) {
    try {
        *_result = _this->make_writable(keep_cache_type);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_init_spec(oiio_ImageBuf_t* _this, oiio_StringView_t* filename, int subimage, int miplevel, bool* _result) {
    try {
        *_result = _this->init_spec(*filename, subimage, miplevel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_write_tiles(oiio_ImageBuf_t* _this, int width, int height, int depth) {
    try {
        _this->set_write_tiles(width, height, depth);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_write_ioproxy(oiio_ImageBuf_t* _this, oiio_IOProxy_t* ioproxy) {
    try {
        _this->set_write_ioproxy(ioproxy);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_op_assign_00(oiio_ImageBuf_t* _this, oiio_ImageBuf_t const* src, oiio_ImageBuf_t const** _result) {
    try {
        *_result = &_this->operator=(*src);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_op_assign_01(oiio_ImageBuf_t* _this, oiio_ImageBuf_t* src, oiio_ImageBuf_t const** _result) {
    try {
        *_result = &_this->operator=(*src);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_copy_metadata(oiio_ImageBuf_t* _this, oiio_ImageBuf_t const* src) {
    try {
        _this->copy_metadata(*src);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_copy_pixels(oiio_ImageBuf_t* _this, oiio_ImageBuf_t const* src, bool* _result) {
    try {
        *_result = _this->copy_pixels(*src);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_copy_00(oiio_ImageBuf_t* _this, oiio_ImageBuf_t const* src, oiio_TypeDesc_t format, bool* _result) {
    try {
        *_result = _this->copy(*src, format);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_copy_01(oiio_ImageBuf_t const* _this, oiio_TypeDesc_t format, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf(_this->copy(format));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_swap(oiio_ImageBuf_t* _this, oiio_ImageBuf_t* other) {
    try {
        _this->swap(*other);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_getchannel(oiio_ImageBuf_t const* _this, int x, int y, int z, int c, unsigned int wrap, float* _result) {
    try {
        *_result = _this->getchannel(x, y, z, c, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_getpixel(oiio_ImageBuf_t const* _this, int x, int y, int z, float* pixel, int maxchannels, unsigned int wrap) {
    try {
        _this->getpixel(x, y, z, pixel, maxchannels, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_initialized(oiio_ImageBuf_t const* _this, bool* _result) {
    try {
        *_result = _this->initialized();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_storage(oiio_ImageBuf_t const* _this, unsigned int* _result) {
    try {
        *_result = static_cast<unsigned int>(_this->storage());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_spec(oiio_ImageBuf_t const* _this, oiio_ImageSpec_t const** _result) {
    try {
        *_result = &_this->spec();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_specmod(oiio_ImageBuf_t* _this, oiio_ImageSpec_t** _result) {
    try {
        *_result = &_this->specmod();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_nativespec(oiio_ImageBuf_t const* _this, oiio_ImageSpec_t const** _result) {
    try {
        *_result = &_this->nativespec();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_has_thumbnail(oiio_ImageBuf_t const* _this, bool* _result) {
    try {
        *_result = _this->has_thumbnail();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_get_thumbnail(oiio_ImageBuf_t const* _this, oiio_ImageBufSharedPtr_t** _result) {
    try {
        *_result = new std::shared_ptr<OIIO::ImageBuf>(_this->get_thumbnail());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_clear_thumbnail(oiio_ImageBuf_t* _this) {
    try {
        _this->clear_thumbnail();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_name(oiio_ImageBuf_t const* _this, oiio_StringView_t** _result) {
    try {
        *_result = new OIIO::string_view(_this->name());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_file_format_name(oiio_ImageBuf_t const* _this, oiio_StringView_t** _result) {
    try {
        *_result = new OIIO::string_view(_this->file_format_name());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_subimage(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->subimage();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_nsubimages(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->nsubimages();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_miplevel(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->miplevel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_nmiplevels(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->nmiplevels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_nchannels(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->nchannels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_xbegin(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->xbegin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_xend(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->xend();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_ybegin(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->ybegin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_yend(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->yend();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_zbegin(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->zbegin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_zend(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->zend();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_xmin(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->xmin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_xmax(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->xmax();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_ymin(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->ymin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_ymax(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->ymax();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_zmin(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->zmin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_zmax(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->zmax();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_orientation(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->orientation();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_oriented_width(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->oriented_width();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_oriented_height(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->oriented_height();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_oriented_x(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->oriented_x();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_oriented_y(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->oriented_y();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_oriented_full_width(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->oriented_full_width();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_oriented_full_height(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->oriented_full_height();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_oriented_full_x(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->oriented_full_x();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_oriented_full_y(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->oriented_full_y();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_roi(oiio_ImageBuf_t const* _this, oiio_ROI_t* _result) {
    try {
        *_result = _this->roi();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_roi_full(oiio_ImageBuf_t const* _this, oiio_ROI_t* _result) {
    try {
        *_result = _this->roi_full();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_contains_roi(oiio_ImageBuf_t const* _this, oiio_ROI_t const* roi, bool* _result) {
    try {
        *_result = _this->contains_roi(*roi);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_pixels_valid(oiio_ImageBuf_t const* _this, bool* _result) {
    try {
        *_result = _this->pixels_valid();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_pixeltype(oiio_ImageBuf_t const* _this, oiio_TypeDesc_t* _result) {
    try {
        *_result = _this->pixeltype();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_localpixels_00(oiio_ImageBuf_t* _this, void** _result) {
    try {
        *_result = _this->localpixels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_localpixels_01(oiio_ImageBuf_t const* _this, void const** _result) {
    try {
        *_result = _this->localpixels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_pixel_stride(oiio_ImageBuf_t const* _this, int64_t* _result) {
    try {
        *_result = _this->pixel_stride();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_scanline_stride(oiio_ImageBuf_t const* _this, int64_t* _result) {
    try {
        *_result = _this->scanline_stride();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_z_stride(oiio_ImageBuf_t const* _this, int64_t* _result) {
    try {
        *_result = _this->z_stride();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_contiguous(oiio_ImageBuf_t const* _this, bool* _result) {
    try {
        *_result = _this->contiguous();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_cachedpixels(oiio_ImageBuf_t const* _this, bool* _result) {
    try {
        *_result = _this->cachedpixels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_imagecache(oiio_ImageBuf_t const* _this, oiio_ImageCacheSharedPtr_t** _result) {
    try {
        *_result = new std::shared_ptr<OIIO::ImageCache>(_this->imagecache());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_pixeladdr_00(oiio_ImageBuf_t const* _this, int x, int y, int z, int ch, void const** _result) {
    try {
        *_result = _this->pixeladdr(x, y, z, ch);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_pixeladdr_01(oiio_ImageBuf_t* _this, int x, int y, int z, int ch, void** _result) {
    try {
        *_result = _this->pixeladdr(x, y, z, ch);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_pixelindex(oiio_ImageBuf_t const* _this, int x, int y, int z, bool check_range, int* _result) {
    try {
        *_result = _this->pixelindex(x, y, z, check_range);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_threads(oiio_ImageBuf_t const* _this, int n) {
    try {
        _this->threads(n);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_threads(oiio_ImageBuf_t const* _this, int* _result) {
    try {
        *_result = _this->threads();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_has_error(oiio_ImageBuf_t const* _this, bool* _result) {
    try {
        *_result = _this->has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_geterror(oiio_ImageBuf_t const* _this, bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_deep(oiio_ImageBuf_t const* _this, bool* _result) {
    try {
        *_result = _this->deep();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_deep_samples(oiio_ImageBuf_t const* _this, int x, int y, int z, int* _result) {
    try {
        *_result = _this->deep_samples(x, y, z);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_deep_pixel_ptr(oiio_ImageBuf_t const* _this, int x, int y, int z, int c, int s, void const** _result) {
    try {
        *_result = _this->deep_pixel_ptr(x, y, z, c, s);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_deep_value(oiio_ImageBuf_t const* _this, int x, int y, int z, int c, int s, float* _result) {
    try {
        *_result = _this->deep_value(x, y, z, c, s);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_deep_value_uint(oiio_ImageBuf_t const* _this, int x, int y, int z, int c, int s, uint32_t* _result) {
    try {
        *_result = _this->deep_value_uint(x, y, z, c, s);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_deep_insert_samples(oiio_ImageBuf_t* _this, int x, int y, int z, int samplepos, int nsamples) {
    try {
        _this->deep_insert_samples(x, y, z, samplepos, nsamples);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_deep_erase_samples(oiio_ImageBuf_t* _this, int x, int y, int z, int samplepos, int nsamples) {
    try {
        _this->deep_erase_samples(x, y, z, samplepos, nsamples);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_copy_deep_pixel(oiio_ImageBuf_t* _this, int x, int y, int z, oiio_ImageBuf_t const* src, int srcx, int srcy, int srcz, bool* _result) {
    try {
        *_result = _this->copy_deep_pixel(x, y, z, *src, srcx, srcy, srcz);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_deepdata(oiio_ImageBuf_t* _this, oiio_DeepData_t** _result) {
    try {
        *_result = _this->deepdata();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_deepdata_const(oiio_ImageBuf_t const* _this, oiio_DeepData_t const** _result) {
    try {
        *_result = _this->deepdata();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_setpixel(oiio_ImageBuf_t* _this, int x, int y, int z, float const* pixel, int maxchannels) {
    try {
        _this->setpixel(x, y, z, pixel, maxchannels);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_deep_samples(oiio_ImageBuf_t* _this, int x, int y, int z, int nsamples) {
    try {
        _this->set_deep_samples(x, y, z, nsamples);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_thumbnail(oiio_ImageBuf_t* _this, oiio_ImageBuf_t const* thumb) {
    try {
        _this->set_thumbnail(*thumb);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_orientation(oiio_ImageBuf_t* _this, int orient) {
    try {
        _this->set_orientation(orient);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_roi_full(oiio_ImageBuf_t* _this, oiio_ROI_t const* newroi) {
    try {
        _this->set_roi_full(*newroi);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_origin(oiio_ImageBuf_t* _this, int x, int y, int z) {
    try {
        _this->set_origin(x, y, z);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_full(oiio_ImageBuf_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend) {
    try {
        _this->set_full(xbegin, xend, ybegin, yend, zbegin, zend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_deep_value_00(oiio_ImageBuf_t* _this, int x, int y, int z, int c, int s, float value) {
    try {
        _this->set_deep_value(x, y, z, c, s, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_deep_value_01(oiio_ImageBuf_t* _this, int x, int y, int z, int c, int s, uint32_t value) {
    try {
        _this->set_deep_value(x, y, z, c, s, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_default(oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_ctor_01(oiio_StringView_t* name, int subimage, int miplevel, oiio_ImageCacheSharedPtr_t* imagecache, oiio_ImageSpec_t const* config, oiio_IOProxy_t* ioproxy, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf(*name, subimage, miplevel, *imagecache, config, ioproxy);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_ctor_02(oiio_StringView_t* name, oiio_ImageCache_t* imagecache, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf(*name, imagecache);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_ctor_03(oiio_ImageSpec_t const* spec, int zero, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf(*spec, static_cast<OIIO::InitializePixels>(zero));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_ctor_04(oiio_StringView_t* name, oiio_ImageSpec_t const* spec, int zero, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf(*name, *spec, static_cast<OIIO::InitializePixels>(zero));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_ctor_05(oiio_ImageSpec_t const* spec, void* buffer, long xstride, long ystride, long zstride, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf(*spec, buffer, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_dtor(oiio_ImageBuf_t* _this) {
    delete _this;
    return 0;
}

int oiio_ImageBufSharedPtr_clear(oiio_ImageBufSharedPtr_t* _this) {
    try {
        (*_this)->clear();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_reset_00(oiio_ImageBufSharedPtr_t* _this) {
    try {
        (*_this)->reset();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_reset_03(oiio_ImageBufSharedPtr_t* _this, oiio_ImageSpec_t const* spec, int zero) {
    try {
        (*_this)->reset(*spec, static_cast<OIIO::InitializePixels>(zero));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_reset_05(oiio_ImageBufSharedPtr_t* _this, oiio_ImageSpec_t const* spec, void* buffer, int64_t xstride, int64_t ystride, int64_t zstride) {
    try {
        (*_this)->reset(*spec, buffer, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_make_writable(oiio_ImageBufSharedPtr_t* _this, bool keep_cache_type, bool* _result) {
    try {
        *_result = (*_this)->make_writable(keep_cache_type);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_init_spec(oiio_ImageBufSharedPtr_t* _this, oiio_StringView_t* filename, int subimage, int miplevel, bool* _result) {
    try {
        *_result = (*_this)->init_spec(*filename, subimage, miplevel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_write_tiles(oiio_ImageBufSharedPtr_t* _this, int width, int height, int depth) {
    try {
        (*_this)->set_write_tiles(width, height, depth);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_write_ioproxy(oiio_ImageBufSharedPtr_t* _this, oiio_IOProxy_t* ioproxy) {
    try {
        (*_this)->set_write_ioproxy(ioproxy);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_op_assign_00(oiio_ImageBufSharedPtr_t* _this, oiio_ImageBuf_t const* src, oiio_ImageBuf_t const** _result) {
    try {
        *_result = &(*_this)->operator=(*src);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_op_assign_01(oiio_ImageBufSharedPtr_t* _this, oiio_ImageBuf_t* src, oiio_ImageBuf_t const** _result) {
    try {
        *_result = &(*_this)->operator=(*src);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_copy_metadata(oiio_ImageBufSharedPtr_t* _this, oiio_ImageBuf_t const* src) {
    try {
        (*_this)->copy_metadata(*src);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_copy_pixels(oiio_ImageBufSharedPtr_t* _this, oiio_ImageBuf_t const* src, bool* _result) {
    try {
        *_result = (*_this)->copy_pixels(*src);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_copy_00(oiio_ImageBufSharedPtr_t* _this, oiio_ImageBuf_t const* src, oiio_TypeDesc_t format, bool* _result) {
    try {
        *_result = (*_this)->copy(*src, format);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_copy_01(oiio_ImageBufSharedPtr_t const* _this, oiio_TypeDesc_t format, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf((*_this)->copy(format));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_swap(oiio_ImageBufSharedPtr_t* _this, oiio_ImageBuf_t* other) {
    try {
        (*_this)->swap(*other);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_getchannel(oiio_ImageBufSharedPtr_t const* _this, int x, int y, int z, int c, unsigned int wrap, float* _result) {
    try {
        *_result = (*_this)->getchannel(x, y, z, c, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_getpixel(oiio_ImageBufSharedPtr_t const* _this, int x, int y, int z, float* pixel, int maxchannels, unsigned int wrap) {
    try {
        (*_this)->getpixel(x, y, z, pixel, maxchannels, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_initialized(oiio_ImageBufSharedPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->initialized();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_storage(oiio_ImageBufSharedPtr_t const* _this, unsigned int* _result) {
    try {
        *_result = static_cast<unsigned int>((*_this)->storage());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_spec(oiio_ImageBufSharedPtr_t const* _this, oiio_ImageSpec_t const** _result) {
    try {
        *_result = &(*_this)->spec();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_specmod(oiio_ImageBufSharedPtr_t* _this, oiio_ImageSpec_t** _result) {
    try {
        *_result = &(*_this)->specmod();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_nativespec(oiio_ImageBufSharedPtr_t const* _this, oiio_ImageSpec_t const** _result) {
    try {
        *_result = &(*_this)->nativespec();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_has_thumbnail(oiio_ImageBufSharedPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->has_thumbnail();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_get_thumbnail(oiio_ImageBufSharedPtr_t const* _this, oiio_ImageBufSharedPtr_t** _result) {
    try {
        *_result = new std::shared_ptr<OIIO::ImageBuf>((*_this)->get_thumbnail());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_clear_thumbnail(oiio_ImageBufSharedPtr_t* _this) {
    try {
        (*_this)->clear_thumbnail();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_name(oiio_ImageBufSharedPtr_t const* _this, oiio_StringView_t** _result) {
    try {
        *_result = new OIIO::string_view((*_this)->name());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_file_format_name(oiio_ImageBufSharedPtr_t const* _this, oiio_StringView_t** _result) {
    try {
        *_result = new OIIO::string_view((*_this)->file_format_name());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_subimage(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->subimage();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_nsubimages(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->nsubimages();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_miplevel(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->miplevel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_nmiplevels(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->nmiplevels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_nchannels(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->nchannels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_xbegin(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->xbegin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_xend(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->xend();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_ybegin(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->ybegin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_yend(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->yend();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_zbegin(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->zbegin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_zend(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->zend();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_xmin(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->xmin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_xmax(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->xmax();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_ymin(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->ymin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_ymax(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->ymax();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_zmin(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->zmin();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_zmax(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->zmax();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_orientation(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->orientation();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_oriented_width(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->oriented_width();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_oriented_height(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->oriented_height();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_oriented_x(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->oriented_x();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_oriented_y(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->oriented_y();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_oriented_full_width(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->oriented_full_width();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_oriented_full_height(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->oriented_full_height();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_oriented_full_x(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->oriented_full_x();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_oriented_full_y(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->oriented_full_y();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_roi(oiio_ImageBufSharedPtr_t const* _this, oiio_ROI_t* _result) {
    try {
        *_result = (*_this)->roi();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_roi_full(oiio_ImageBufSharedPtr_t const* _this, oiio_ROI_t* _result) {
    try {
        *_result = (*_this)->roi_full();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_contains_roi(oiio_ImageBufSharedPtr_t const* _this, oiio_ROI_t const* roi, bool* _result) {
    try {
        *_result = (*_this)->contains_roi(*roi);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_pixels_valid(oiio_ImageBufSharedPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->pixels_valid();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_pixeltype(oiio_ImageBufSharedPtr_t const* _this, oiio_TypeDesc_t* _result) {
    try {
        *_result = (*_this)->pixeltype();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_localpixels_00(oiio_ImageBufSharedPtr_t* _this, void** _result) {
    try {
        *_result = (*_this)->localpixels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_localpixels_01(oiio_ImageBufSharedPtr_t const* _this, void const** _result) {
    try {
        *_result = (*_this)->localpixels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_pixel_stride(oiio_ImageBufSharedPtr_t const* _this, int64_t* _result) {
    try {
        *_result = (*_this)->pixel_stride();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_scanline_stride(oiio_ImageBufSharedPtr_t const* _this, int64_t* _result) {
    try {
        *_result = (*_this)->scanline_stride();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_z_stride(oiio_ImageBufSharedPtr_t const* _this, int64_t* _result) {
    try {
        *_result = (*_this)->z_stride();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_contiguous(oiio_ImageBufSharedPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->contiguous();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_cachedpixels(oiio_ImageBufSharedPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->cachedpixels();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_imagecache(oiio_ImageBufSharedPtr_t const* _this, oiio_ImageCacheSharedPtr_t** _result) {
    try {
        *_result = new std::shared_ptr<OIIO::ImageCache>((*_this)->imagecache());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_pixeladdr_00(oiio_ImageBufSharedPtr_t const* _this, int x, int y, int z, int ch, void const** _result) {
    try {
        *_result = (*_this)->pixeladdr(x, y, z, ch);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_pixeladdr_01(oiio_ImageBufSharedPtr_t* _this, int x, int y, int z, int ch, void** _result) {
    try {
        *_result = (*_this)->pixeladdr(x, y, z, ch);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_pixelindex(oiio_ImageBufSharedPtr_t const* _this, int x, int y, int z, bool check_range, int* _result) {
    try {
        *_result = (*_this)->pixelindex(x, y, z, check_range);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_threads(oiio_ImageBufSharedPtr_t const* _this, int n) {
    try {
        (*_this)->threads(n);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_threads(oiio_ImageBufSharedPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->threads();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_has_error(oiio_ImageBufSharedPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_geterror(oiio_ImageBufSharedPtr_t const* _this, bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string((*_this)->geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_deep(oiio_ImageBufSharedPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->deep();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_deep_samples(oiio_ImageBufSharedPtr_t const* _this, int x, int y, int z, int* _result) {
    try {
        *_result = (*_this)->deep_samples(x, y, z);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_deep_pixel_ptr(oiio_ImageBufSharedPtr_t const* _this, int x, int y, int z, int c, int s, void const** _result) {
    try {
        *_result = (*_this)->deep_pixel_ptr(x, y, z, c, s);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_deep_value(oiio_ImageBufSharedPtr_t const* _this, int x, int y, int z, int c, int s, float* _result) {
    try {
        *_result = (*_this)->deep_value(x, y, z, c, s);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_deep_value_uint(oiio_ImageBufSharedPtr_t const* _this, int x, int y, int z, int c, int s, uint32_t* _result) {
    try {
        *_result = (*_this)->deep_value_uint(x, y, z, c, s);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_deep_insert_samples(oiio_ImageBufSharedPtr_t* _this, int x, int y, int z, int samplepos, int nsamples) {
    try {
        (*_this)->deep_insert_samples(x, y, z, samplepos, nsamples);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_deep_erase_samples(oiio_ImageBufSharedPtr_t* _this, int x, int y, int z, int samplepos, int nsamples) {
    try {
        (*_this)->deep_erase_samples(x, y, z, samplepos, nsamples);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_copy_deep_pixel(oiio_ImageBufSharedPtr_t* _this, int x, int y, int z, oiio_ImageBuf_t const* src, int srcx, int srcy, int srcz, bool* _result) {
    try {
        *_result = (*_this)->copy_deep_pixel(x, y, z, *src, srcx, srcy, srcz);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_deepdata(oiio_ImageBufSharedPtr_t* _this, oiio_DeepData_t** _result) {
    try {
        *_result = (*_this)->deepdata();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_deepdata_const(oiio_ImageBufSharedPtr_t const* _this, oiio_DeepData_t const** _result) {
    try {
        *_result = (*_this)->deepdata();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_setpixel(oiio_ImageBufSharedPtr_t* _this, int x, int y, int z, float const* pixel, int maxchannels) {
    try {
        (*_this)->setpixel(x, y, z, pixel, maxchannels);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_deep_samples(oiio_ImageBufSharedPtr_t* _this, int x, int y, int z, int nsamples) {
    try {
        (*_this)->set_deep_samples(x, y, z, nsamples);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_thumbnail(oiio_ImageBufSharedPtr_t* _this, oiio_ImageBuf_t const* thumb) {
    try {
        (*_this)->set_thumbnail(*thumb);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_orientation(oiio_ImageBufSharedPtr_t* _this, int orient) {
    try {
        (*_this)->set_orientation(orient);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_roi_full(oiio_ImageBufSharedPtr_t* _this, oiio_ROI_t const* newroi) {
    try {
        (*_this)->set_roi_full(*newroi);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_origin(oiio_ImageBufSharedPtr_t* _this, int x, int y, int z) {
    try {
        (*_this)->set_origin(x, y, z);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_full(oiio_ImageBufSharedPtr_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend) {
    try {
        (*_this)->set_full(xbegin, xend, ybegin, yend, zbegin, zend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_deep_value_00(oiio_ImageBufSharedPtr_t* _this, int x, int y, int z, int c, int s, float value) {
    try {
        (*_this)->set_deep_value(x, y, z, c, s, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_set_deep_value_01(oiio_ImageBufSharedPtr_t* _this, int x, int y, int z, int c, int s, uint32_t value) {
    try {
        (*_this)->set_deep_value(x, y, z, c, s, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufSharedPtr_dtor(oiio_ImageBufSharedPtr_t* _this) {
    delete _this;
    return 0;
}

int oiio_IteratorBase_x(oiio_IteratorBase_t const* _this, int* _result) {
    try {
        *_result = _this->x();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_y(oiio_IteratorBase_t const* _this, int* _result) {
    try {
        *_result = _this->y();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_z(oiio_IteratorBase_t const* _this, int* _result) {
    try {
        *_result = _this->z();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_valid_00(oiio_IteratorBase_t const* _this, bool* _result) {
    try {
        *_result = _this->valid();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_valid_01(oiio_IteratorBase_t const* _this, int x_, int y_, int z_, bool* _result) {
    try {
        *_result = _this->valid(x_, y_, z_);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_exists_00(oiio_IteratorBase_t const* _this, int x_, int y_, int z_, bool* _result) {
    try {
        *_result = _this->exists(x_, y_, z_);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_exists_01(oiio_IteratorBase_t const* _this, bool* _result) {
    try {
        *_result = _this->exists();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_done(oiio_IteratorBase_t const* _this, bool* _result) {
    try {
        *_result = _this->done();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_deep_samples(oiio_IteratorBase_t const* _this, int* _result) {
    try {
        *_result = _this->deep_samples();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_wrap(oiio_IteratorBase_t const* _this, unsigned int* _result) {
    try {
        *_result = static_cast<unsigned int>(_this->wrap());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_pos(oiio_IteratorBase_t* _this, int x_, int y_, int z_) {
    try {
        _this->pos(x_, y_, z_);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_op_inc_00(oiio_IteratorBase_t* _this) {
    try {
        _this->operator++();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_op_inc_01(oiio_IteratorBase_t* _this, int param00) {
    try {
        _this->operator++(param00);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_range(oiio_IteratorBase_t const* _this, oiio_ROI_t* _result) {
    try {
        *_result = _this->range();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_IteratorBase_rerange(oiio_IteratorBase_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, unsigned int wrap) {
    try {
        _this->rerange(xbegin, xend, ybegin, yend, zbegin, zend, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_op_assign(oiio_Iterator_t* _this, oiio_Iterator_t const* param00, oiio_Iterator_t** _result) {
    try {
        *_result = &_this->operator=(*param00);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_rawptr(oiio_Iterator_t const* _this, void** _result) {
    try {
        *_result = _this->rawptr();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_set_deep_samples(oiio_Iterator_t* _this, int n) {
    try {
        _this->set_deep_samples(n);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_deep_value(oiio_Iterator_t const* _this, int c, int s, float* _result) {
    try {
        *_result = _this->deep_value(c, s);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_deep_value_uint(oiio_Iterator_t const* _this, int c, int s, uint32_t* _result) {
    try {
        *_result = _this->deep_value_uint(c, s);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_set_deep_value_00(oiio_Iterator_t* _this, int c, int s, float value) {
    try {
        _this->set_deep_value(c, s, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_set_deep_value_01(oiio_Iterator_t* _this, int c, int s, uint32_t value) {
    try {
        _this->set_deep_value(c, s, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_x(oiio_Iterator_t const* _this, int* _result) {
    try {
        *_result = _this->x();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_y(oiio_Iterator_t const* _this, int* _result) {
    try {
        *_result = _this->y();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_z(oiio_Iterator_t const* _this, int* _result) {
    try {
        *_result = _this->z();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_valid_00(oiio_Iterator_t const* _this, bool* _result) {
    try {
        *_result = _this->valid();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_valid_01(oiio_Iterator_t const* _this, int x_, int y_, int z_, bool* _result) {
    try {
        *_result = _this->valid(x_, y_, z_);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_exists_00(oiio_Iterator_t const* _this, int x_, int y_, int z_, bool* _result) {
    try {
        *_result = _this->exists(x_, y_, z_);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_exists_01(oiio_Iterator_t const* _this, bool* _result) {
    try {
        *_result = _this->exists();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_done(oiio_Iterator_t const* _this, bool* _result) {
    try {
        *_result = _this->done();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_deep_samples(oiio_Iterator_t const* _this, int* _result) {
    try {
        *_result = _this->deep_samples();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_wrap(oiio_Iterator_t const* _this, unsigned int* _result) {
    try {
        *_result = static_cast<unsigned int>(_this->wrap());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_pos(oiio_Iterator_t* _this, int x_, int y_, int z_) {
    try {
        _this->pos(x_, y_, z_);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_op_inc_00(oiio_Iterator_t* _this) {
    try {
        _this->operator++();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_op_inc_01(oiio_Iterator_t* _this, int param00) {
    try {
        _this->operator++(param00);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_range(oiio_Iterator_t const* _this, oiio_ROI_t* _result) {
    try {
        *_result = _this->range();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_rerange(oiio_Iterator_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, unsigned int wrap) {
    try {
        _this->rerange(xbegin, xend, ybegin, yend, zbegin, zend, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_ctor_00(oiio_ImageBuf_t* ib, unsigned int wrap, oiio_Iterator_t** _result) {
    try {
        *_result = new OIIO::ImageBuf::Iterator<float, float>(*ib, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_ctor_01(oiio_ImageBuf_t* ib, int x, int y, int z, unsigned int wrap, oiio_Iterator_t** _result) {
    try {
        *_result = new OIIO::ImageBuf::Iterator<float, float>(*ib, x, y, z, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_ctor_02(oiio_ImageBuf_t* ib, oiio_ROI_t const* roi, unsigned int wrap, oiio_Iterator_t** _result) {
    try {
        *_result = new OIIO::ImageBuf::Iterator<float, float>(*ib, *roi, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_ctor_03(oiio_ImageBuf_t* ib, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, unsigned int wrap, oiio_Iterator_t** _result) {
    try {
        *_result = new OIIO::ImageBuf::Iterator<float, float>(*ib, xbegin, xend, ybegin, yend, zbegin, zend, static_cast<OIIO::ImageBuf::WrapMode>(wrap));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_Iterator_dtor(oiio_Iterator_t* _this) {
    delete _this;
    return 0;
}

int oiio_ImageCacheSharedPtr_get_perthread_info(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCachePerThreadInfo_t* thread_info, oiio_ImageCachePerThreadInfo_t** _result) {
    try {
        *_result = (*_this)->get_perthread_info(thread_info);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_create_thread_info(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCachePerThreadInfo_t** _result) {
    try {
        *_result = (*_this)->create_thread_info();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_destroy_thread_info(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCachePerThreadInfo_t* thread_info) {
    try {
        (*_this)->destroy_thread_info(thread_info);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_image_handle(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, oiio_ImageCachePerThreadInfo_t* thread_info, oiio_TextureOpt_v2_t const* options, oiio_ImageCacheFile_t** _result) {
    try {
        *_result = (*_this)->get_image_handle(*filename, thread_info, options);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_good(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* file, bool* _result) {
    try {
        *_result = (*_this)->good(file);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_filename_from_handle(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* handle, oiio_ustring_t** _result) {
    try {
        *_result = new OIIO::ustring((*_this)->filename_from_handle(handle));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_resolve_filename(oiio_ImageCacheSharedPtr_t const* _this, oiio_String_t const* filename, oiio_String_t** _result) {
    try {
        *_result = new std::string((*_this)->resolve_filename(*filename));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_image_info(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, oiio_ustring_t* dataname, oiio_TypeDesc_t datatype, void* data, bool* _result) {
    try {
        *_result = (*_this)->get_image_info(*filename, subimage, miplevel, *dataname, datatype, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_image_info_from_handle(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, oiio_ustring_t* dataname, oiio_TypeDesc_t datatype, void* data, bool* _result) {
    try {
        *_result = (*_this)->get_image_info(file, thread_info, subimage, miplevel, *dataname, datatype, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_imagespec(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, oiio_ImageSpec_t* spec, int subimage, int miplevel, bool native, bool* _result) {
    try {
        *_result = (*_this)->get_imagespec(*filename, *spec, subimage, miplevel, native);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_imagespec_from_handle(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, oiio_ImageSpec_t* spec, int subimage, int miplevel, bool native, bool* _result) {
    try {
        *_result = (*_this)->get_imagespec(file, thread_info, *spec, subimage, miplevel, native);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_imagespec(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, bool native, oiio_ImageSpec_t const** _result) {
    try {
        *_result = (*_this)->imagespec(*filename, subimage, miplevel, native);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_imagespec_from_handle(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, bool native, oiio_ImageSpec_t const** _result) {
    try {
        *_result = (*_this)->imagespec(file, thread_info, subimage, miplevel, native);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_thumbnail(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, oiio_ImageBuf_t* thumbnail, int subimage, bool* _result) {
    try {
        *_result = (*_this)->get_thumbnail(*filename, *thumbnail, subimage);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_thumbnail_from_handle(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, oiio_ImageBuf_t* thumbnail, int subimage, bool* _result) {
    try {
        *_result = (*_this)->get_thumbnail(file, thread_info, *thumbnail, subimage);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_pixels_00(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, oiio_TypeDesc_t format, void* result, int64_t xstride, int64_t ystride, int64_t zstride, int cache_chbegin, int cache_chend, bool* _result) {
    try {
        *_result = (*_this)->get_pixels(*filename, subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, format, result, xstride, ystride, zstride, cache_chbegin, cache_chend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_pixels_01(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, oiio_TypeDesc_t format, void* result, int64_t xstride, int64_t ystride, int64_t zstride, int cache_chbegin, int cache_chend, bool* _result) {
    try {
        *_result = (*_this)->get_pixels(file, thread_info, subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, format, result, xstride, ystride, zstride, cache_chbegin, cache_chend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_pixels_02(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_TypeDesc_t format, void* result, bool* _result) {
    try {
        *_result = (*_this)->get_pixels(*filename, subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, format, result);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_pixels_03(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_TypeDesc_t format, void* result, bool* _result) {
    try {
        *_result = (*_this)->get_pixels(file, thread_info, subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, format, result);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_invalidate_00(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, bool force) {
    try {
        (*_this)->invalidate(*filename, force);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_invalidate_01(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* file, bool force) {
    try {
        (*_this)->invalidate(file, force);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_invalidate_all(oiio_ImageCacheSharedPtr_t* _this, bool force) {
    try {
        (*_this)->invalidate_all(force);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_close(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename) {
    try {
        (*_this)->close(*filename);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_close_all(oiio_ImageCacheSharedPtr_t* _this) {
    try {
        (*_this)->close_all();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_tile(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, int x, int y, int z, int chbegin, int chend, oiio_ImageCacheTile_t** _result) {
    try {
        *_result = (*_this)->get_tile(*filename, subimage, miplevel, x, y, z, chbegin, chend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_get_tile_from_handle(oiio_ImageCacheSharedPtr_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, int x, int y, int z, int chbegin, int chend, oiio_ImageCacheTile_t** _result) {
    try {
        *_result = (*_this)->get_tile(file, thread_info, subimage, miplevel, x, y, z, chbegin, chend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_release_tile(oiio_ImageCacheSharedPtr_t const* _this, oiio_ImageCacheTile_t* tile) {
    try {
        (*_this)->release_tile(tile);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_tile_format(oiio_ImageCacheSharedPtr_t const* _this, oiio_ImageCacheTile_t const* tile, oiio_TypeDesc_t* _result) {
    try {
        *_result = (*_this)->tile_format(tile);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_tile_roi(oiio_ImageCacheSharedPtr_t const* _this, oiio_ImageCacheTile_t const* tile, oiio_ROI_t* _result) {
    try {
        *_result = (*_this)->tile_roi(tile);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_tile_pixels(oiio_ImageCacheSharedPtr_t const* _this, oiio_ImageCacheTile_t* tile, oiio_TypeDesc_t* format, void const** _result) {
    try {
        *_result = (*_this)->tile_pixels(tile, *format);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_add_tile(oiio_ImageCacheSharedPtr_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, int x, int y, int z, int chbegin, int chend, oiio_TypeDesc_t format, void const* buffer, int64_t xstride, int64_t ystride, int64_t zstride, bool copy, bool* _result) {
    try {
        *_result = (*_this)->add_tile(*filename, subimage, miplevel, x, y, z, chbegin, chend, format, buffer, xstride, ystride, zstride, copy);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_has_error(oiio_ImageCacheSharedPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_geterror(oiio_ImageCacheSharedPtr_t const* _this, bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string((*_this)->geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_getstats(oiio_ImageCacheSharedPtr_t const* _this, int level, oiio_String_t** _result) {
    try {
        *_result = new std::string((*_this)->getstats(level));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_reset_stats(oiio_ImageCacheSharedPtr_t* _this) {
    try {
        (*_this)->reset_stats();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_dtor(oiio_ImageCacheSharedPtr_t* _this) {
    delete _this;
    return 0;
}

int oiio_ImageCache_create(bool shared, oiio_ImageCacheSharedPtr_t** _result) {
    try {
        *_result = new std::shared_ptr<OIIO::ImageCache>(OIIO::ImageCache::create(shared));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_destroy(oiio_ImageCacheSharedPtr_t* cache, bool teardown) {
    try {
        OIIO::ImageCache::destroy(*cache, teardown);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_perthread_info(oiio_ImageCache_t* _this, oiio_ImageCachePerThreadInfo_t* thread_info, oiio_ImageCachePerThreadInfo_t** _result) {
    try {
        *_result = _this->get_perthread_info(thread_info);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_create_thread_info(oiio_ImageCache_t* _this, oiio_ImageCachePerThreadInfo_t** _result) {
    try {
        *_result = _this->create_thread_info();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_destroy_thread_info(oiio_ImageCache_t* _this, oiio_ImageCachePerThreadInfo_t* thread_info) {
    try {
        _this->destroy_thread_info(thread_info);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_image_handle(oiio_ImageCache_t* _this, oiio_ustring_t* filename, oiio_ImageCachePerThreadInfo_t* thread_info, oiio_TextureOpt_v2_t const* options, oiio_ImageCacheFile_t** _result) {
    try {
        *_result = _this->get_image_handle(*filename, thread_info, options);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_good(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* file, bool* _result) {
    try {
        *_result = _this->good(file);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_filename_from_handle(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* handle, oiio_ustring_t** _result) {
    try {
        *_result = new OIIO::ustring(_this->filename_from_handle(handle));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_resolve_filename(oiio_ImageCache_t const* _this, oiio_String_t const* filename, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->resolve_filename(*filename));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_image_info(oiio_ImageCache_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, oiio_ustring_t* dataname, oiio_TypeDesc_t datatype, void* data, bool* _result) {
    try {
        *_result = _this->get_image_info(*filename, subimage, miplevel, *dataname, datatype, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_image_info_from_handle(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, oiio_ustring_t* dataname, oiio_TypeDesc_t datatype, void* data, bool* _result) {
    try {
        *_result = _this->get_image_info(file, thread_info, subimage, miplevel, *dataname, datatype, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_imagespec(oiio_ImageCache_t* _this, oiio_ustring_t* filename, oiio_ImageSpec_t* spec, int subimage, int miplevel, bool native, bool* _result) {
    try {
        *_result = _this->get_imagespec(*filename, *spec, subimage, miplevel, native);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_imagespec_from_handle(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, oiio_ImageSpec_t* spec, int subimage, int miplevel, bool native, bool* _result) {
    try {
        *_result = _this->get_imagespec(file, thread_info, *spec, subimage, miplevel, native);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_imagespec(oiio_ImageCache_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, bool native, oiio_ImageSpec_t const** _result) {
    try {
        *_result = _this->imagespec(*filename, subimage, miplevel, native);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_imagespec_from_handle(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, bool native, oiio_ImageSpec_t const** _result) {
    try {
        *_result = _this->imagespec(file, thread_info, subimage, miplevel, native);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_thumbnail(oiio_ImageCache_t* _this, oiio_ustring_t* filename, oiio_ImageBuf_t* thumbnail, int subimage, bool* _result) {
    try {
        *_result = _this->get_thumbnail(*filename, *thumbnail, subimage);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_thumbnail_from_handle(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, oiio_ImageBuf_t* thumbnail, int subimage, bool* _result) {
    try {
        *_result = _this->get_thumbnail(file, thread_info, *thumbnail, subimage);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_pixels_00(oiio_ImageCache_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, oiio_TypeDesc_t format, void* result, int64_t xstride, int64_t ystride, int64_t zstride, int cache_chbegin, int cache_chend, bool* _result) {
    try {
        *_result = _this->get_pixels(*filename, subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, format, result, xstride, ystride, zstride, cache_chbegin, cache_chend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_pixels_01(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, oiio_TypeDesc_t format, void* result, int64_t xstride, int64_t ystride, int64_t zstride, int cache_chbegin, int cache_chend, bool* _result) {
    try {
        *_result = _this->get_pixels(file, thread_info, subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, format, result, xstride, ystride, zstride, cache_chbegin, cache_chend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_pixels_02(oiio_ImageCache_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_TypeDesc_t format, void* result, bool* _result) {
    try {
        *_result = _this->get_pixels(*filename, subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, format, result);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_pixels_03(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_TypeDesc_t format, void* result, bool* _result) {
    try {
        *_result = _this->get_pixels(file, thread_info, subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, format, result);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_invalidate_00(oiio_ImageCache_t* _this, oiio_ustring_t* filename, bool force) {
    try {
        _this->invalidate(*filename, force);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_invalidate_01(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* file, bool force) {
    try {
        _this->invalidate(file, force);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_invalidate_all(oiio_ImageCache_t* _this, bool force) {
    try {
        _this->invalidate_all(force);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_close(oiio_ImageCache_t* _this, oiio_ustring_t* filename) {
    try {
        _this->close(*filename);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_close_all(oiio_ImageCache_t* _this) {
    try {
        _this->close_all();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_tile(oiio_ImageCache_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, int x, int y, int z, int chbegin, int chend, oiio_ImageCacheTile_t** _result) {
    try {
        *_result = _this->get_tile(*filename, subimage, miplevel, x, y, z, chbegin, chend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_get_tile_from_handle(oiio_ImageCache_t* _this, oiio_ImageCacheFile_t* file, oiio_ImageCachePerThreadInfo_t* thread_info, int subimage, int miplevel, int x, int y, int z, int chbegin, int chend, oiio_ImageCacheTile_t** _result) {
    try {
        *_result = _this->get_tile(file, thread_info, subimage, miplevel, x, y, z, chbegin, chend);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_release_tile(oiio_ImageCache_t const* _this, oiio_ImageCacheTile_t* tile) {
    try {
        _this->release_tile(tile);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_tile_format(oiio_ImageCache_t const* _this, oiio_ImageCacheTile_t const* tile, oiio_TypeDesc_t* _result) {
    try {
        *_result = _this->tile_format(tile);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_tile_roi(oiio_ImageCache_t const* _this, oiio_ImageCacheTile_t const* tile, oiio_ROI_t* _result) {
    try {
        *_result = _this->tile_roi(tile);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_tile_pixels(oiio_ImageCache_t const* _this, oiio_ImageCacheTile_t* tile, oiio_TypeDesc_t* format, void const** _result) {
    try {
        *_result = _this->tile_pixels(tile, *format);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_add_tile(oiio_ImageCache_t* _this, oiio_ustring_t* filename, int subimage, int miplevel, int x, int y, int z, int chbegin, int chend, oiio_TypeDesc_t format, void const* buffer, int64_t xstride, int64_t ystride, int64_t zstride, bool copy, bool* _result) {
    try {
        *_result = _this->add_tile(*filename, subimage, miplevel, x, y, z, chbegin, chend, format, buffer, xstride, ystride, zstride, copy);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_has_error(oiio_ImageCache_t const* _this, bool* _result) {
    try {
        *_result = _this->has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_geterror(oiio_ImageCache_t const* _this, bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_getstats(oiio_ImageCache_t const* _this, int level, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->getstats(level));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_reset_stats(oiio_ImageCache_t* _this) {
    try {
        _this->reset_stats();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_dtor(oiio_ImageCache_t* _this) {
    delete _this;
    return 0;
}

int oiio_ROI_defined(oiio_ROI_t const* _this, bool* _result) {
    *_result = _this->defined();
    return 0;
}

int oiio_ROI_width(oiio_ROI_t const* _this, int* _result) {
    *_result = _this->width();
    return 0;
}

int oiio_ROI_height(oiio_ROI_t const* _this, int* _result) {
    *_result = _this->height();
    return 0;
}

int oiio_ROI_depth(oiio_ROI_t const* _this, int* _result) {
    *_result = _this->depth();
    return 0;
}

int oiio_ROI_nchannels(oiio_ROI_t const* _this, int* _result) {
    *_result = _this->nchannels();
    return 0;
}

int oiio_ROI_npixels(oiio_ROI_t const* _this, uint64_t* _result) {
    *_result = _this->npixels();
    return 0;
}

int oiio_ROI_All(oiio_ROI_t* _result) {
    *_result = OIIO::ROI::All();
    return 0;
}

int oiio_ROI_contains_region(oiio_ROI_t const* _this, int x, int y, int z, int ch, bool* _result) {
    *_result = _this->contains(x, y, z, ch);
    return 0;
}

int oiio_ROI_contains(oiio_ROI_t const* _this, oiio_ROI_t const* other, bool* _result) {
    *_result = _this->contains(*other);
    return 0;
}

int oiio_ROI_default(oiio_ROI_t* _result) {
    new (_result) OIIO::ROI();
    return 0;
}

int oiio_ROI_with_dimensions(int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, oiio_ROI_t* _result) {
    new (_result) OIIO::ROI(xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend);
    return 0;
}

int oiio_ImageInputPtr_format_name(oiio_ImageInputPtr_t const* _this, char const** _result) {
    try {
        *_result = (*_this)->format_name();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_spec(oiio_ImageInputPtr_t const* _this, oiio_ImageSpec_t const** _result) {
    try {
        *_result = &(*_this)->spec();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_spec_from_subimage(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, oiio_ImageSpec_t** _result) {
    try {
        *_result = new OIIO::ImageSpec((*_this)->spec(subimage, miplevel));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_spec_dimensions(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, oiio_ImageSpec_t** _result) {
    try {
        *_result = new OIIO::ImageSpec((*_this)->spec_dimensions(subimage, miplevel));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_get_thumbnail(oiio_ImageInputPtr_t* _this, oiio_ImageBuf_t* thumb, int subimage, bool* _result) {
    try {
        *_result = (*_this)->get_thumbnail(*thumb, subimage);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_close(oiio_ImageInputPtr_t* _this, bool* _result) {
    try {
        *_result = (*_this)->close();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_current_subimage(oiio_ImageInputPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->current_subimage();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_current_miplevel(oiio_ImageInputPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->current_miplevel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_seek_subimage_00(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, bool* _result) {
    try {
        *_result = (*_this)->seek_subimage(subimage, miplevel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_scanline_00(oiio_ImageInputPtr_t* _this, int y, int z, oiio_TypeDesc_t format, void* data, int64_t xstride, bool* _result) {
    try {
        *_result = (*_this)->read_scanline(y, z, format, data, xstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_scanline_01(oiio_ImageInputPtr_t* _this, int y, int z, float* data, bool* _result) {
    try {
        *_result = (*_this)->read_scanline(y, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_scanlines(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int ybegin, int yend, int z, int chbegin, int chend, oiio_TypeDesc_t format, void* data, int64_t xstride, int64_t ystride, bool* _result) {
    try {
        *_result = (*_this)->read_scanlines(subimage, miplevel, ybegin, yend, z, chbegin, chend, format, data, xstride, ystride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_tile_00(oiio_ImageInputPtr_t* _this, int x, int y, int z, oiio_TypeDesc_t format, void* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = (*_this)->read_tile(x, y, z, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_tile_01(oiio_ImageInputPtr_t* _this, int x, int y, int z, float* data, bool* _result) {
    try {
        *_result = (*_this)->read_tile(x, y, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_tiles(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, oiio_TypeDesc_t format, void* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = (*_this)->read_tiles(subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_native_deep_scanlines(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int ybegin, int yend, int z, int chbegin, int chend, oiio_DeepData_t* deepdata, bool* _result) {
    try {
        *_result = (*_this)->read_native_deep_scanlines(subimage, miplevel, ybegin, yend, z, chbegin, chend, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_native_deep_tiles(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, oiio_DeepData_t* deepdata, bool* _result) {
    try {
        *_result = (*_this)->read_native_deep_tiles(subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_native_deep_image(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, oiio_DeepData_t* deepdata, bool* _result) {
    try {
        *_result = (*_this)->read_native_deep_image(subimage, miplevel, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_native_scanline(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int y, int z, void* data, bool* _result) {
    try {
        *_result = (*_this)->read_native_scanline(subimage, miplevel, y, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_native_scanlines_00(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int ybegin, int yend, int z, void* data, bool* _result) {
    try {
        *_result = (*_this)->read_native_scanlines(subimage, miplevel, ybegin, yend, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_native_scanlines_01(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int ybegin, int yend, int z, int chbegin, int chend, void* data, bool* _result) {
    try {
        *_result = (*_this)->read_native_scanlines(subimage, miplevel, ybegin, yend, z, chbegin, chend, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_native_tile(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int x, int y, int z, void* data, bool* _result) {
    try {
        *_result = (*_this)->read_native_tile(subimage, miplevel, x, y, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_native_tiles_00(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, void* data, bool* _result) {
    try {
        *_result = (*_this)->read_native_tiles(subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_read_native_tiles_01(oiio_ImageInputPtr_t* _this, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, void* data, bool* _result) {
    try {
        *_result = (*_this)->read_native_tiles(subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_set_ioproxy(oiio_ImageInputPtr_t* _this, oiio_IOProxy_t* ioproxy, bool* _result) {
    try {
        *_result = (*_this)->set_ioproxy(ioproxy);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_has_error(oiio_ImageInputPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_geterror(oiio_ImageInputPtr_t const* _this, bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string((*_this)->geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_threads(oiio_ImageInputPtr_t* _this, int n) {
    try {
        (*_this)->threads(n);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_threads_const(oiio_ImageInputPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->threads();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_lock(oiio_ImageInputPtr_t const* _this) {
    try {
        (*_this)->lock();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_unlock(oiio_ImageInputPtr_t const* _this) {
    try {
        (*_this)->unlock();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_try_lock(oiio_ImageInputPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->try_lock();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInputPtr_dtor(oiio_ImageInputPtr_t* _this) {
    delete _this;
    return 0;
}

int oiio_ImageInput_format_name(oiio_ImageInput_t const* _this, char const** _result) {
    try {
        *_result = _this->format_name();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_spec(oiio_ImageInput_t const* _this, oiio_ImageSpec_t const** _result) {
    try {
        *_result = &_this->spec();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_spec_from_subimage(oiio_ImageInput_t* _this, int subimage, int miplevel, oiio_ImageSpec_t** _result) {
    try {
        *_result = new OIIO::ImageSpec(_this->spec(subimage, miplevel));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_spec_dimensions(oiio_ImageInput_t* _this, int subimage, int miplevel, oiio_ImageSpec_t** _result) {
    try {
        *_result = new OIIO::ImageSpec(_this->spec_dimensions(subimage, miplevel));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_get_thumbnail(oiio_ImageInput_t* _this, oiio_ImageBuf_t* thumb, int subimage, bool* _result) {
    try {
        *_result = _this->get_thumbnail(*thumb, subimage);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_close(oiio_ImageInput_t* _this, bool* _result) {
    try {
        *_result = _this->close();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_current_subimage(oiio_ImageInput_t const* _this, int* _result) {
    try {
        *_result = _this->current_subimage();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_current_miplevel(oiio_ImageInput_t const* _this, int* _result) {
    try {
        *_result = _this->current_miplevel();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_seek_subimage_00(oiio_ImageInput_t* _this, int subimage, int miplevel, bool* _result) {
    try {
        *_result = _this->seek_subimage(subimage, miplevel);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_scanline_00(oiio_ImageInput_t* _this, int y, int z, oiio_TypeDesc_t format, void* data, int64_t xstride, bool* _result) {
    try {
        *_result = _this->read_scanline(y, z, format, data, xstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_scanline_01(oiio_ImageInput_t* _this, int y, int z, float* data, bool* _result) {
    try {
        *_result = _this->read_scanline(y, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_scanlines(oiio_ImageInput_t* _this, int subimage, int miplevel, int ybegin, int yend, int z, int chbegin, int chend, oiio_TypeDesc_t format, void* data, int64_t xstride, int64_t ystride, bool* _result) {
    try {
        *_result = _this->read_scanlines(subimage, miplevel, ybegin, yend, z, chbegin, chend, format, data, xstride, ystride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_tile_00(oiio_ImageInput_t* _this, int x, int y, int z, oiio_TypeDesc_t format, void* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = _this->read_tile(x, y, z, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_tile_01(oiio_ImageInput_t* _this, int x, int y, int z, float* data, bool* _result) {
    try {
        *_result = _this->read_tile(x, y, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_tiles(oiio_ImageInput_t* _this, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, oiio_TypeDesc_t format, void* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = _this->read_tiles(subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_native_deep_scanlines(oiio_ImageInput_t* _this, int subimage, int miplevel, int ybegin, int yend, int z, int chbegin, int chend, oiio_DeepData_t* deepdata, bool* _result) {
    try {
        *_result = _this->read_native_deep_scanlines(subimage, miplevel, ybegin, yend, z, chbegin, chend, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_native_deep_tiles(oiio_ImageInput_t* _this, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, oiio_DeepData_t* deepdata, bool* _result) {
    try {
        *_result = _this->read_native_deep_tiles(subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_native_deep_image(oiio_ImageInput_t* _this, int subimage, int miplevel, oiio_DeepData_t* deepdata, bool* _result) {
    try {
        *_result = _this->read_native_deep_image(subimage, miplevel, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_native_scanline(oiio_ImageInput_t* _this, int subimage, int miplevel, int y, int z, void* data, bool* _result) {
    try {
        *_result = _this->read_native_scanline(subimage, miplevel, y, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_native_scanlines_00(oiio_ImageInput_t* _this, int subimage, int miplevel, int ybegin, int yend, int z, void* data, bool* _result) {
    try {
        *_result = _this->read_native_scanlines(subimage, miplevel, ybegin, yend, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_native_scanlines_01(oiio_ImageInput_t* _this, int subimage, int miplevel, int ybegin, int yend, int z, int chbegin, int chend, void* data, bool* _result) {
    try {
        *_result = _this->read_native_scanlines(subimage, miplevel, ybegin, yend, z, chbegin, chend, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_native_tile(oiio_ImageInput_t* _this, int subimage, int miplevel, int x, int y, int z, void* data, bool* _result) {
    try {
        *_result = _this->read_native_tile(subimage, miplevel, x, y, z, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_native_tiles_00(oiio_ImageInput_t* _this, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, void* data, bool* _result) {
    try {
        *_result = _this->read_native_tiles(subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_read_native_tiles_01(oiio_ImageInput_t* _this, int subimage, int miplevel, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, int chbegin, int chend, void* data, bool* _result) {
    try {
        *_result = _this->read_native_tiles(subimage, miplevel, xbegin, xend, ybegin, yend, zbegin, zend, chbegin, chend, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_set_ioproxy(oiio_ImageInput_t* _this, oiio_IOProxy_t* ioproxy, bool* _result) {
    try {
        *_result = _this->set_ioproxy(ioproxy);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_has_error(oiio_ImageInput_t const* _this, bool* _result) {
    try {
        *_result = _this->has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_geterror(oiio_ImageInput_t const* _this, bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_threads(oiio_ImageInput_t* _this, int n) {
    try {
        _this->threads(n);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_threads_const(oiio_ImageInput_t const* _this, int* _result) {
    try {
        *_result = _this->threads();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_lock(oiio_ImageInput_t const* _this) {
    try {
        _this->lock();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_unlock(oiio_ImageInput_t const* _this) {
    try {
        _this->unlock();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_try_lock(oiio_ImageInput_t const* _this, bool* _result) {
    try {
        *_result = _this->try_lock();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_dtor(oiio_ImageInput_t* _this) {
    delete _this;
    return 0;
}

int oiio_ImageOutputPtr_format_name(oiio_ImageOutputPtr_t const* _this, char const** _result) {
    try {
        *_result = (*_this)->format_name();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_spec(oiio_ImageOutputPtr_t const* _this, oiio_ImageSpec_t const** _result) {
    try {
        *_result = &(*_this)->spec();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_close(oiio_ImageOutputPtr_t* _this, bool* _result) {
    try {
        *_result = (*_this)->close();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_write_scanline(oiio_ImageOutputPtr_t* _this, int y, int z, oiio_TypeDesc_t format, void const* data, int64_t xstride, bool* _result) {
    try {
        *_result = (*_this)->write_scanline(y, z, format, data, xstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_write_scanlines(oiio_ImageOutputPtr_t* _this, int ybegin, int yend, int z, oiio_TypeDesc_t format, void const* data, int64_t xstride, int64_t ystride, bool* _result) {
    try {
        *_result = (*_this)->write_scanlines(ybegin, yend, z, format, data, xstride, ystride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_write_tile(oiio_ImageOutputPtr_t* _this, int x, int y, int z, oiio_TypeDesc_t format, void const* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = (*_this)->write_tile(x, y, z, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_write_tiles(oiio_ImageOutputPtr_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_TypeDesc_t format, void const* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = (*_this)->write_tiles(xbegin, xend, ybegin, yend, zbegin, zend, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_write_rectangle(oiio_ImageOutputPtr_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_TypeDesc_t format, void const* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = (*_this)->write_rectangle(xbegin, xend, ybegin, yend, zbegin, zend, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_write_deep_scanlines(oiio_ImageOutputPtr_t* _this, int ybegin, int yend, int z, oiio_DeepData_t const* deepdata, bool* _result) {
    try {
        *_result = (*_this)->write_deep_scanlines(ybegin, yend, z, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_write_deep_tiles(oiio_ImageOutputPtr_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_DeepData_t const* deepdata, bool* _result) {
    try {
        *_result = (*_this)->write_deep_tiles(xbegin, xend, ybegin, yend, zbegin, zend, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_write_deep_image(oiio_ImageOutputPtr_t* _this, oiio_DeepData_t const* deepdata, bool* _result) {
    try {
        *_result = (*_this)->write_deep_image(*deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_set_thumbnail(oiio_ImageOutputPtr_t* _this, oiio_ImageBuf_t const* thumb, bool* _result) {
    try {
        *_result = (*_this)->set_thumbnail(*thumb);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_copy_image(oiio_ImageOutputPtr_t* _this, oiio_ImageInput_t* in, bool* _result) {
    try {
        *_result = (*_this)->copy_image(in);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_set_ioproxy(oiio_ImageOutputPtr_t* _this, oiio_IOProxy_t* ioproxy, bool* _result) {
    try {
        *_result = (*_this)->set_ioproxy(ioproxy);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_has_error(oiio_ImageOutputPtr_t const* _this, bool* _result) {
    try {
        *_result = (*_this)->has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_geterror(oiio_ImageOutputPtr_t const* _this, bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string((*_this)->geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_setthreads(oiio_ImageOutputPtr_t* _this, int n) {
    try {
        (*_this)->threads(n);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_getthreads(oiio_ImageOutputPtr_t const* _this, int* _result) {
    try {
        *_result = (*_this)->threads();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutputPtr_dtor(oiio_ImageOutputPtr_t* _this) {
    delete _this;
    return 0;
}

int oiio_ImageOutput_format_name(oiio_ImageOutput_t const* _this, char const** _result) {
    try {
        *_result = _this->format_name();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_spec(oiio_ImageOutput_t const* _this, oiio_ImageSpec_t const** _result) {
    try {
        *_result = &_this->spec();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_close(oiio_ImageOutput_t* _this, bool* _result) {
    try {
        *_result = _this->close();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_write_scanline(oiio_ImageOutput_t* _this, int y, int z, oiio_TypeDesc_t format, void const* data, int64_t xstride, bool* _result) {
    try {
        *_result = _this->write_scanline(y, z, format, data, xstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_write_scanlines(oiio_ImageOutput_t* _this, int ybegin, int yend, int z, oiio_TypeDesc_t format, void const* data, int64_t xstride, int64_t ystride, bool* _result) {
    try {
        *_result = _this->write_scanlines(ybegin, yend, z, format, data, xstride, ystride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_write_tile(oiio_ImageOutput_t* _this, int x, int y, int z, oiio_TypeDesc_t format, void const* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = _this->write_tile(x, y, z, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_write_tiles(oiio_ImageOutput_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_TypeDesc_t format, void const* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = _this->write_tiles(xbegin, xend, ybegin, yend, zbegin, zend, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_write_rectangle(oiio_ImageOutput_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_TypeDesc_t format, void const* data, int64_t xstride, int64_t ystride, int64_t zstride, bool* _result) {
    try {
        *_result = _this->write_rectangle(xbegin, xend, ybegin, yend, zbegin, zend, format, data, xstride, ystride, zstride);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_write_deep_scanlines(oiio_ImageOutput_t* _this, int ybegin, int yend, int z, oiio_DeepData_t const* deepdata, bool* _result) {
    try {
        *_result = _this->write_deep_scanlines(ybegin, yend, z, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_write_deep_tiles(oiio_ImageOutput_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, oiio_DeepData_t const* deepdata, bool* _result) {
    try {
        *_result = _this->write_deep_tiles(xbegin, xend, ybegin, yend, zbegin, zend, *deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_write_deep_image(oiio_ImageOutput_t* _this, oiio_DeepData_t const* deepdata, bool* _result) {
    try {
        *_result = _this->write_deep_image(*deepdata);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_set_thumbnail(oiio_ImageOutput_t* _this, oiio_ImageBuf_t const* thumb, bool* _result) {
    try {
        *_result = _this->set_thumbnail(*thumb);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_copy_image(oiio_ImageOutput_t* _this, oiio_ImageInput_t* in, bool* _result) {
    try {
        *_result = _this->copy_image(in);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_set_ioproxy(oiio_ImageOutput_t* _this, oiio_IOProxy_t* ioproxy, bool* _result) {
    try {
        *_result = _this->set_ioproxy(ioproxy);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_has_error(oiio_ImageOutput_t const* _this, bool* _result) {
    try {
        *_result = _this->has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_geterror(oiio_ImageOutput_t const* _this, bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_setthreads(oiio_ImageOutput_t* _this, int n) {
    try {
        _this->threads(n);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_getthreads(oiio_ImageOutput_t const* _this, int* _result) {
    try {
        *_result = _this->threads();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_dtor(oiio_ImageOutput_t* _this) {
    delete _this;
    return 0;
}

int oiio_ImageSpec_set_format(oiio_ImageSpec_t* _this, oiio_TypeDesc_t fmt) {
    _this->set_format(fmt);
    return 0;
}

int oiio_ImageSpec_default_channel_names(oiio_ImageSpec_t* _this) {
    _this->default_channel_names();
    return 0;
}

int oiio_ImageSpec_channel_bytes_00(oiio_ImageSpec_t const* _this, size_t* _result) {
    *_result = _this->channel_bytes();
    return 0;
}

int oiio_ImageSpec_channel_bytes_01(oiio_ImageSpec_t const* _this, int chan, bool native, size_t* _result) {
    *_result = _this->channel_bytes(chan, native);
    return 0;
}

int oiio_ImageSpec_pixel_bytes_00(oiio_ImageSpec_t const* _this, bool native, size_t* _result) {
    *_result = _this->pixel_bytes(native);
    return 0;
}

int oiio_ImageSpec_pixel_bytes_01(oiio_ImageSpec_t const* _this, int chbegin, int chend, bool native, size_t* _result) {
    *_result = _this->pixel_bytes(chbegin, chend, native);
    return 0;
}

int oiio_ImageSpec_scanline_bytes(oiio_ImageSpec_t const* _this, bool native, uint64_t* _result) {
    *_result = _this->scanline_bytes(native);
    return 0;
}

int oiio_ImageSpec_tile_pixels(oiio_ImageSpec_t const* _this, uint64_t* _result) {
    *_result = _this->tile_pixels();
    return 0;
}

int oiio_ImageSpec_tile_bytes(oiio_ImageSpec_t const* _this, bool native, uint64_t* _result) {
    *_result = _this->tile_bytes(native);
    return 0;
}

int oiio_ImageSpec_image_pixels(oiio_ImageSpec_t const* _this, uint64_t* _result) {
    *_result = _this->image_pixels();
    return 0;
}

int oiio_ImageSpec_image_bytes(oiio_ImageSpec_t const* _this, bool native, uint64_t* _result) {
    *_result = _this->image_bytes(native);
    return 0;
}

int oiio_ImageSpec_size_t_safe(oiio_ImageSpec_t const* _this, bool* _result) {
    *_result = _this->size_t_safe();
    return 0;
}

int oiio_ImageSpec_auto_stride_00(int64_t* xstride, int64_t* ystride, int64_t* zstride, int64_t channelsize, int nchannels, int width, int height) {
    OIIO::ImageSpec::auto_stride(*xstride, *ystride, *zstride, channelsize, nchannels, width, height);
    return 0;
}

int oiio_ImageSpec_auto_stride_01(int64_t* xstride, int64_t* ystride, int64_t* zstride, oiio_TypeDesc_t format, int nchannels, int width, int height) {
    OIIO::ImageSpec::auto_stride(*xstride, *ystride, *zstride, format, nchannels, width, height);
    return 0;
}

int oiio_ImageSpec_auto_stride_02(int64_t* xstride, oiio_TypeDesc_t format, int nchannels) {
    OIIO::ImageSpec::auto_stride(*xstride, format, nchannels);
    return 0;
}

int oiio_ImageSpec_metadata_val(oiio_ParamValue_t const* p, bool human, oiio_String_t** _result) {
    try {
        *_result = new std::string(OIIO::ImageSpec::metadata_val(*p, human));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_serialize(oiio_ImageSpec_t const* _this, unsigned int format, unsigned int verbose, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->serialize(static_cast<OIIO::ImageSpec::SerialFormat>(format), static_cast<OIIO::ImageSpec::SerialVerbose>(verbose)));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_to_xml(oiio_ImageSpec_t const* _this, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->to_xml());
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_from_xml(oiio_ImageSpec_t* _this, char const* xml) {
    try {
        _this->from_xml(xml);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_valid_tile_range(oiio_ImageSpec_t* _this, int xbegin, int xend, int ybegin, int yend, int zbegin, int zend, bool* _result) {
    *_result = _this->valid_tile_range(xbegin, xend, ybegin, yend, zbegin, zend);
    return 0;
}

int oiio_ImageSpec_channelformat(oiio_ImageSpec_t const* _this, int chan, oiio_TypeDesc_t* _result) {
    try {
        *_result = _this->channelformat(chan);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_channelformats(oiio_ImageSpec_t const* _this, oiio_VecTypeDesc_t* formats) {
    try {
        _this->get_channelformats(*formats);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_roi(oiio_ImageSpec_t const* _this, oiio_ROI_t* _result) {
    *_result = _this->roi();
    return 0;
}

int oiio_ImageSpec_roi_full(oiio_ImageSpec_t const* _this, oiio_ROI_t* _result) {
    *_result = _this->roi_full();
    return 0;
}

int oiio_ImageSpec_set_roi(oiio_ImageSpec_t* _this, oiio_ROI_t const* r) {
    _this->set_roi(*r);
    return 0;
}

int oiio_ImageSpec_set_roi_full(oiio_ImageSpec_t* _this, oiio_ROI_t const* r) {
    _this->set_roi_full(*r);
    return 0;
}

int oiio_ImageSpec_set_colorspace(oiio_ImageSpec_t* _this, oiio_StringView_t* name) {
    try {
        _this->set_colorspace(*name);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_copy_dimensions(oiio_ImageSpec_t* _this, oiio_ImageSpec_t const* other) {
    try {
        _this->copy_dimensions(*other);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_undefined(oiio_ImageSpec_t const* _this, bool* _result) {
    *_result = _this->undefined();
    return 0;
}

int oiio_ImageSpec_new(oiio_TypeDesc_t format, oiio_ImageSpec_t** _result) {
    *_result = new OIIO::ImageSpec(format);
    return 0;
}

int oiio_ImageSpec_with_dimensions(int xres, int yres, int nchans, oiio_TypeDesc_t fmt, oiio_ImageSpec_t** _result) {
    *_result = new OIIO::ImageSpec(xres, yres, nchans, fmt);
    return 0;
}

int oiio_ImageSpec_with_region(oiio_ROI_t const* roi, oiio_TypeDesc_t fmt, oiio_ImageSpec_t** _result) {
    *_result = new OIIO::ImageSpec(*roi, fmt);
    return 0;
}

int oiio_ImageSpec_dtor(oiio_ImageSpec_t* _this) {
    delete _this;
    return 0;
}

int oiio_ParamValue_op_assign_00(oiio_ParamValue_t* _this, oiio_ParamValue_t const* p, oiio_ParamValue_t const** _result) {
    *_result = &_this->operator=(*p);
    return 0;
}

int oiio_ParamValue_op_assign_01(oiio_ParamValue_t* _this, oiio_ParamValue_t* p, oiio_ParamValue_t const** _result) {
    *_result = &_this->operator=(*p);
    return 0;
}

int oiio_ParamValue_name(oiio_ParamValue_t const* _this, oiio_ustring_t const** _result) {
    *_result = &_this->name();
    return 0;
}

int oiio_ParamValue_uname(oiio_ParamValue_t const* _this, oiio_ustring_t const** _result) {
    *_result = &_this->uname();
    return 0;
}

int oiio_ParamValue_type(oiio_ParamValue_t const* _this, oiio_TypeDesc_t* _result) {
    *_result = _this->type();
    return 0;
}

int oiio_ParamValue_nvalues(oiio_ParamValue_t const* _this, int* _result) {
    *_result = _this->nvalues();
    return 0;
}

int oiio_ParamValue_data(oiio_ParamValue_t const* _this, void const** _result) {
    *_result = _this->data();
    return 0;
}

int oiio_ParamValue_datasize(oiio_ParamValue_t const* _this, int* _result) {
    *_result = _this->datasize();
    return 0;
}

int oiio_ParamValue_interp_00(oiio_ParamValue_t const* _this, unsigned int* _result) {
    *_result = static_cast<unsigned int>(_this->interp());
    return 0;
}

int oiio_ParamValue_interp_01(oiio_ParamValue_t* _this, unsigned int i) {
    _this->interp(static_cast<OIIO::ParamValue::Interp>(i));
    return 0;
}

int oiio_ParamValue_is_nonlocal(oiio_ParamValue_t const* _this, bool* _result) {
    *_result = _this->is_nonlocal();
    return 0;
}

int oiio_ParamValue_get_int(oiio_ParamValue_t const* _this, int defaultval, int* _result) {
    try {
        *_result = _this->get_int(defaultval);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValue_get_int_indexed(oiio_ParamValue_t const* _this, int index, int defaultval, int* _result) {
    try {
        *_result = _this->get_int_indexed(index, defaultval);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValue_get_float(oiio_ParamValue_t const* _this, float defaultval, float* _result) {
    try {
        *_result = _this->get_float(defaultval);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValue_get_float_indexed(oiio_ParamValue_t const* _this, int index, float defaultval, float* _result) {
    try {
        *_result = _this->get_float_indexed(index, defaultval);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValue_get_string(oiio_ParamValue_t const* _this, int maxsize, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->get_string(maxsize));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValue_get_string_indexed(oiio_ParamValue_t const* _this, int index, oiio_String_t** _result) {
    try {
        *_result = new std::string(_this->get_string_indexed(index));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValue_get_ustring(oiio_ParamValue_t const* _this, int maxsize, oiio_ustring_t** _result) {
    try {
        *_result = new OIIO::ustring(_this->get_ustring(maxsize));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValue_get_ustring_indexed(oiio_ParamValue_t const* _this, int index, oiio_ustring_t** _result) {
    try {
        *_result = new OIIO::ustring(_this->get_ustring_indexed(index));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValue_default(oiio_ParamValue_t** _result) {
    *_result = new OIIO::ParamValue();
    return 0;
}

int oiio_ParamValue_dtor(oiio_ParamValue_t* _this) {
    delete _this;
    return 0;
}

int oiio_ParamValueList_grow(oiio_ParamValueList_t* _this, oiio_ParamValue_t** _result) {
    try {
        *_result = &_this->grow();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_add_or_replace(oiio_ParamValueList_t* _this, oiio_ParamValue_t const* pv, bool casesensitive) {
    try {
        _this->add_or_replace(*pv, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_sort(oiio_ParamValueList_t* _this, bool casesensitive) {
    try {
        _this->sort(casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_merge(oiio_ParamValueList_t* _this, oiio_ParamValueList_t const* other, bool override) {
    try {
        _this->merge(*other, override);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_free(oiio_ParamValueList_t* _this) {
    try {
        _this->free();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_default(oiio_ParamValueList_t** _result) {
    try {
        *_result = new OIIO::ParamValueList();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_dtor(oiio_ParamValueList_t* _this) {
    delete _this;
    return 0;
}

int oiio_TextureSystemSharedPtr_dtor(oiio_TextureSystemSharedPtr_t* _this) {
    delete _this;
    return 0;
}

int oiio_TextureSystem_destroy(oiio_TextureSystemSharedPtr_t* ts, bool teardown_imagecache) {
    try {
        OIIO::TextureSystem::destroy(*ts, teardown_imagecache);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TextureSystem_dtor(oiio_TextureSystem_t* _this) {
    delete _this;
    return 0;
}

int oiio_TextureOpt_v2_default(oiio_TextureOpt_v2_t** _result) {
    try {
        *_result = new OIIO::TextureOpt();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TextureOpt_v2_dtor(oiio_TextureOpt_v2_t* _this) {
    delete _this;
    return 0;
}

int oiio_TextureOptBatch_v1_default(oiio_TextureOptBatch_v1_t** _result) {
    try {
        *_result = new OIIO::TextureOptBatch();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TextureOptBatch_v1_dtor(oiio_TextureOptBatch_v1_t* _this) {
    delete _this;
    return 0;
}

int oiio_TypeDesc_c_str(oiio_TypeDesc_t const* _this, char const** _result) {
    try {
        *_result = _this->c_str();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TypeDesc_numelements(oiio_TypeDesc_t const* _this, size_t* _result) {
    *_result = _this->numelements();
    return 0;
}

int oiio_TypeDesc_basevalues(oiio_TypeDesc_t const* _this, size_t* _result) {
    *_result = _this->basevalues();
    return 0;
}

int oiio_TypeDesc_is_array(oiio_TypeDesc_t const* _this, bool* _result) {
    *_result = _this->is_array();
    return 0;
}

int oiio_TypeDesc_is_unsized_array(oiio_TypeDesc_t const* _this, bool* _result) {
    *_result = _this->is_unsized_array();
    return 0;
}

int oiio_TypeDesc_is_sized_array(oiio_TypeDesc_t const* _this, bool* _result) {
    *_result = _this->is_sized_array();
    return 0;
}

int oiio_TypeDesc_size(oiio_TypeDesc_t const* _this, size_t* _result) {
    *_result = _this->size();
    return 0;
}

int oiio_TypeDesc_elementtype(oiio_TypeDesc_t const* _this, oiio_TypeDesc_t* _result) {
    *_result = _this->elementtype();
    return 0;
}

int oiio_TypeDesc_elementsize(oiio_TypeDesc_t const* _this, size_t* _result) {
    *_result = _this->elementsize();
    return 0;
}

int oiio_TypeDesc_scalartype(oiio_TypeDesc_t const* _this, oiio_TypeDesc_t* _result) {
    try {
        *_result = _this->scalartype();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TypeDesc_basesize(oiio_TypeDesc_t const* _this, size_t* _result) {
    *_result = _this->basesize();
    return 0;
}

int oiio_TypeDesc_is_floating_point(oiio_TypeDesc_t const* _this, bool* _result) {
    *_result = _this->is_floating_point();
    return 0;
}

int oiio_TypeDesc_is_signed(oiio_TypeDesc_t const* _this, bool* _result) {
    *_result = _this->is_signed();
    return 0;
}

int oiio_TypeDesc_is_unknown(oiio_TypeDesc_t const* _this, bool* _result) {
    *_result = _this->is_unknown();
    return 0;
}

int oiio_TypeDesc_op_eq(oiio_TypeDesc_t const* _this, oiio_TypeDesc_t const* t, bool* _result) {
    *_result = _this->operator==(*t);
    return 0;
}

int oiio_TypeDesc_equivalent(oiio_TypeDesc_t const* _this, oiio_TypeDesc_t const* b, bool* _result) {
    *_result = _this->equivalent(*b);
    return 0;
}

int oiio_TypeDesc_is_vec2(oiio_TypeDesc_t const* _this, unsigned int b, bool* _result) {
    *_result = _this->is_vec2(static_cast<OIIO::TypeDesc::BASETYPE>(b));
    return 0;
}

int oiio_TypeDesc_is_vec3(oiio_TypeDesc_t const* _this, unsigned int b, bool* _result) {
    *_result = _this->is_vec3(static_cast<OIIO::TypeDesc::BASETYPE>(b));
    return 0;
}

int oiio_TypeDesc_is_vec4(oiio_TypeDesc_t const* _this, unsigned int b, bool* _result) {
    *_result = _this->is_vec4(static_cast<OIIO::TypeDesc::BASETYPE>(b));
    return 0;
}

int oiio_TypeDesc_is_box2(oiio_TypeDesc_t const* _this, unsigned int b, bool* _result) {
    *_result = _this->is_box2(static_cast<OIIO::TypeDesc::BASETYPE>(b));
    return 0;
}

int oiio_TypeDesc_is_box3(oiio_TypeDesc_t const* _this, unsigned int b, bool* _result) {
    *_result = _this->is_box3(static_cast<OIIO::TypeDesc::BASETYPE>(b));
    return 0;
}

int oiio_TypeDesc_unarray(oiio_TypeDesc_t* _this) {
    _this->unarray();
    return 0;
}

int oiio_TypeDesc_ctor_00(unsigned int btype, unsigned int agg, unsigned int semantics, int arraylen, oiio_TypeDesc_t* _result) {
    new (_result) OIIO::TypeDesc(static_cast<OIIO::TypeDesc::BASETYPE>(btype), static_cast<OIIO::TypeDesc::AGGREGATE>(agg), static_cast<OIIO::TypeDesc::VECSEMANTICS>(semantics), arraylen);
    return 0;
}

int oiio_TypeDesc_ctor_01(unsigned int btype, int arraylen, oiio_TypeDesc_t* _result) {
    new (_result) OIIO::TypeDesc(static_cast<OIIO::TypeDesc::BASETYPE>(btype), arraylen);
    return 0;
}

int oiio_TypeDesc_ctor_02(unsigned int btype, unsigned int agg, int arraylen, oiio_TypeDesc_t* _result) {
    new (_result) OIIO::TypeDesc(static_cast<OIIO::TypeDesc::BASETYPE>(btype), static_cast<OIIO::TypeDesc::AGGREGATE>(agg), arraylen);
    return 0;
}

int oiio_VecTypeDesc_data(oiio_VecTypeDesc_t* _this, oiio_TypeDesc_t** _result) {
    *_result = _this->data();
    return 0;
}

int oiio_VecTypeDesc_data_const(oiio_VecTypeDesc_t const* _this, oiio_TypeDesc_t const** _result) {
    *_result = _this->data();
    return 0;
}

int oiio_VecTypeDesc_empty(oiio_VecTypeDesc_t const* _this, bool* _result) {
    *_result = _this->empty();
    return 0;
}

int oiio_VecTypeDesc_size(oiio_VecTypeDesc_t const* _this, size_t* _result) {
    *_result = _this->size();
    return 0;
}

int oiio_VecTypeDesc_max_size(oiio_VecTypeDesc_t const* _this, size_t* _result) {
    *_result = _this->max_size();
    return 0;
}

int oiio_VecTypeDesc_capacity(oiio_VecTypeDesc_t const* _this, size_t* _result) {
    *_result = _this->capacity();
    return 0;
}

int oiio_VecTypeDesc_clear(oiio_VecTypeDesc_t* _this) {
    _this->clear();
    return 0;
}

int oiio_VecTypeDesc_pop_back(oiio_VecTypeDesc_t* _this) {
    _this->pop_back();
    return 0;
}

int oiio_VecTypeDesc_op_index(oiio_VecTypeDesc_t const* _this, size_t __n, oiio_TypeDesc_t const** _result) {
    *_result = &_this->operator[](__n);
    return 0;
}

int oiio_VecTypeDesc_default(oiio_VecTypeDesc_t** _result) {
    *_result = new std::vector<OIIO::TypeDesc>();
    return 0;
}

int oiio_VecTypeDesc_dtor(oiio_VecTypeDesc_t* _this) {
    delete _this;
    return 0;
}

int oiio_ustring_c_str(oiio_ustring_t const* _this, char const** _result) {
    *_result = _this->c_str();
    return 0;
}

int oiio_ustring_data(oiio_ustring_t const* _this, char const** _result) {
    *_result = _this->data();
    return 0;
}

int oiio_ustring_hash(oiio_ustring_t const* _this, uint64_t* _result) {
    *_result = _this->hash();
    return 0;
}

int oiio_ustring_size(oiio_ustring_t const* _this, size_t* _result) {
    *_result = _this->size();
    return 0;
}

int oiio_ustring_empty(oiio_ustring_t const* _this, bool* _result) {
    *_result = _this->empty();
    return 0;
}

int oiio_ustring_op_lt(oiio_ustring_t const* _this, oiio_ustring_t const* x, bool* _result) {
    *_result = _this->operator<(*x);
    return 0;
}

int oiio_ustring_default(oiio_ustring_t** _result) {
    *_result = new OIIO::ustring();
    return 0;
}

int oiio_ustring_new(char const* str, oiio_ustring_t** _result) {
    try {
        *_result = new OIIO::ustring(str);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ustring_new_from_parts(char const* str, unsigned long len, oiio_ustring_t** _result) {
    try {
        *_result = new OIIO::ustring(str, len);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ustring_dtor(oiio_ustring_t* _this) {
    delete _this;
    return 0;
}

int oiio_oiio_M33fParam_t_data(oiio_oiio_M33fParam_t_t const* _this, float const** _result) {
    *_result = _this->data();
    return 0;
}

int oiio_oiio_M33fParam_t_dtor(oiio_oiio_M33fParam_t_t* _this) {
    delete _this;
    return 0;
}

int oiio_openimageio_version(int* _result) {
    try {
        *_result = OIIO::openimageio_version();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_has_error(bool* _result) {
    try {
        *_result = OIIO::has_error();
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_geterror(bool clear, oiio_String_t** _result) {
    try {
        *_result = new std::string(OIIO::geterror(clear));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_set_attribute(oiio_StringView_t* name, oiio_TypeDesc_t type, void const* val, bool* _result) {
    try {
        *_result = OIIO::attribute(*name, type, val);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_attribute(oiio_StringView_t* name, oiio_TypeDesc_t type, void* val, bool* _result) {
    try {
        *_result = OIIO::getattribute(*name, type, val);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_all_channeltypes(oiio_DeepData_t const* _this, oiio_TypeDesc_t const** types, long long* num_types) {
    try {
        bblext::DeepData_all_channeltypes(*_this, types, num_types);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_all_samples(oiio_DeepData_t const* _this, unsigned int const** samples, long long* num_types) {
    try {
        bblext::DeepData_all_samples(*_this, samples, num_types);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_all_data(oiio_DeepData_t const* _this, char const** data, long long* num_types) {
    try {
        bblext::DeepData_all_data(*_this, data, num_types);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_channelname(oiio_DeepData_t const* dd, int c, char const** _result) {
    try {
        *_result = bblext::DeepData_channelname(*dd, c);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_DeepData_set_all_samples(oiio_DeepData_t* dd, unsigned int const* samples, unsigned long num) {
    try {
        bblext::DeepData_set_all_samples(*dd, samples, num);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_WrapMode_from_string(char const* name, unsigned int* _result) {
    try {
        *_result = static_cast<unsigned int>(bblext::ImageBuf_WrapMode_from_string(name));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_write(oiio_ImageBuf_t const* buf, oiio_StringView_t const* file_name, bool* _result) {
    try {
        *_result = bblext::ImageBuf_write(*buf, *file_name);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_write_with_spec(oiio_ImageBuf_t const* buf, oiio_StringView_t const* file_name, oiio_TypeDesc_t type_desc, oiio_StringView_t const* file_format, bool* _result) {
    try {
        *_result = bblext::ImageBuf_write_with_spec(*buf, *file_name, type_desc, *file_format);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_get_pixels(oiio_ImageBuf_t const* buf, oiio_ROI_t roi, unsigned int base_type, void* result, bool* _result) {
    try {
        *_result = bblext::ImageBuf_get_pixels(*buf, roi, static_cast<OIIO::TypeDesc::BASETYPE>(base_type), result);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_pixels_f32(oiio_ImageBuf_t* buf, oiio_ROI_t roi, oiio_CspanF32_t* pixels, bool* _result) {
    try {
        *_result = bblext::ImageBuf_set_pixels_f32(*buf, roi, *pixels);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_pixels_f64(oiio_ImageBuf_t* buf, oiio_ROI_t roi, oiio_CspanF64_t* pixels, bool* _result) {
    try {
        *_result = bblext::ImageBuf_set_pixels_f64(*buf, roi, *pixels);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_pixels_u32(oiio_ImageBuf_t* buf, oiio_ROI_t roi, oiio_CspanU32_t* pixels, bool* _result) {
    try {
        *_result = bblext::ImageBuf_set_pixels_u32(*buf, roi, *pixels);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_pixels_u16(oiio_ImageBuf_t* buf, oiio_ROI_t roi, oiio_CspanU16_t* pixels, bool* _result) {
    try {
        *_result = bblext::ImageBuf_set_pixels_u16(*buf, roi, *pixels);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_set_pixels_u8(oiio_ImageBuf_t* buf, oiio_ROI_t roi, oiio_CspanU8_t* pixels, bool* _result) {
    try {
        *_result = bblext::ImageBuf_set_pixels_u8(*buf, roi, *pixels);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_expand_roi_full(oiio_ImageBuf_t* buf) {
    try {
        bblext::ImageBuf_expand_roi_full(*buf);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBuf_from_dimensions(int width, int height, int nchannels, oiio_TypeDesc_t format, oiio_StringView_t* color_space, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf(bblext::ImageBuf_from_dimensions(width, height, nchannels, format, *color_space));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_zero(oiio_ImageBuf_t* dst, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::zero(*dst, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_checker(oiio_ImageBuf_t* dst, int width, int height, int depth, oiio_CspanF32_t* color1, oiio_CspanF32_t* color2, int xoffset, int yoffset, int zoffset, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::checker(*dst, width, height, depth, *color1, *color2, xoffset, yoffset, zoffset, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_fill(oiio_ImageBuf_t* dst, oiio_CspanF32_t* values, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::fill(*dst, *values, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_fill_vertical(oiio_ImageBuf_t* dst, oiio_CspanF32_t* top, oiio_CspanF32_t* bottom, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::fill(*dst, *top, *bottom, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_fill_corners(oiio_ImageBuf_t* dst, oiio_CspanF32_t* topleft, oiio_CspanF32_t* topright, oiio_CspanF32_t* bottomleft, oiio_CspanF32_t* bottomright, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::fill(*dst, *topleft, *topright, *bottomleft, *bottomright, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_noise(oiio_ImageBuf_t* dst, oiio_StringView_t* noisetype, float A, float B, bool mono, int seed, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::noise(*dst, *noisetype, A, B, mono, seed, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_over(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* A, oiio_ImageBuf_t const* B, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::over(*dst, *A, *B, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_from_over(oiio_ImageBuf_t const* A, oiio_ImageBuf_t const* B, oiio_ROI_t roi, int nthreads, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf(OIIO::ImageBufAlgo::over(*A, *B, roi, nthreads));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_zover(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* A, oiio_ImageBuf_t const* B, bool z_zeroisinf, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::zover(*dst, *A, *B, z_zeroisinf, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_reorient(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::reorient(*dst, *src, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_rotate(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, float angle, oiio_Filter2D_t* filter, bool recompute_roi, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::rotate(*dst, *src, angle, filter, recompute_roi, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_rotate_around(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, float angle, float center_x, float center_y, oiio_Filter2D_t* filter, bool recompute_roi, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::rotate(*dst, *src, angle, center_x, center_y, filter, recompute_roi, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_rotate90(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::rotate90(*dst, *src, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_rotate180(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::rotate180(*dst, *src, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_rotate270(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::rotate270(*dst, *src, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_compare(oiio_ImageBuf_t const* A, oiio_ImageBuf_t const* B, float failthresh, float warnthresh, oiio_ROI_t roi, int nthreads, oiio_CompareResults_t* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::compare(*A, *B, failthresh, warnthresh, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_render_text(oiio_ImageBuf_t* dst, int x, int y, oiio_StringView_t* text, int fontsize, oiio_StringView_t* fontname, oiio_CspanF32_t* textcolor, int alignx, int aligny, int shadow, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::render_text(*dst, x, y, *text, fontsize, *fontname, *textcolor, static_cast<OIIO::ImageBufAlgo::TextAlignX>(alignx), static_cast<OIIO::ImageBufAlgo::TextAlignY>(aligny), shadow, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_colorconvert(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_StringView_t* fromspace, oiio_StringView_t* tospace, bool unpremult, oiio_StringView_t* context_key, oiio_StringView_t* context_value, oiio_ColorConfig_t const* colorconfig, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::colorconvert(*dst, *src, *fromspace, *tospace, unpremult, *context_key, *context_value, colorconfig, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_resample(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, bool interpolate, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::resample(*dst, *src, interpolate, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_resize(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ParamValueSpan_t* options, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::resize(*dst, *src, *options, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_warp(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_oiio_M33fParam_t_t* M, oiio_Filter2D_t const* filter, bool recompute_roi, unsigned int wrap, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::warp(*dst, *src, *M, filter, recompute_roi, static_cast<OIIO::ImageBuf::WrapMode>(wrap), roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_st_warp(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ImageBuf_t const* stbuf, oiio_Filter2D_t const* filter, int chan_s, int chan_t, bool flip_s, bool flip_t, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::st_warp(*dst, *src, *stbuf, filter, chan_s, chan_t, flip_s, flip_t, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_cut(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::cut(*dst, *src, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_invert(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* A, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::invert(*dst, *A, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_channel_sum(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_CspanF32_t* weights, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::channel_sum(*dst, *src, *weights, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_contrast_remap(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_CspanF32_t* black, oiio_CspanF32_t* white, oiio_CspanF32_t* min, oiio_CspanF32_t* max, oiio_CspanF32_t* scontrast, oiio_CspanF32_t* sthresh, oiio_ROI_t param08, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::contrast_remap(*dst, *src, *black, *white, *min, *max, *scontrast, *sthresh, param08, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_saturate(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, float scale, int firstchannel, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::saturate(*dst, *src, scale, firstchannel, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_unsharp_mask(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_StringView_t* kernel, float width, float contrast, float threshold, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::unsharp_mask(*dst, *src, *kernel, width, contrast, threshold, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_premult(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::premult(*dst, *src, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_unpremult(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::unpremult(*dst, *src, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_repremult(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::repremult(*dst, *src, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_convolve(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ImageBuf_t const* kernel, bool normalize, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::convolve(*dst, *src, *kernel, normalize, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_from_kernel(oiio_StringView_t* name, float width, float height, float depth, bool normalize, oiio_ImageBuf_t** _result) {
    try {
        *_result = new OIIO::ImageBuf(OIIO::ImageBufAlgo::make_kernel(*name, width, height, depth, normalize));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_computePixelHashSHA1(oiio_ImageBuf_t const* src, oiio_StringView_t* extrainfo, oiio_ROI_t roi, int blocksize, int nthreads, oiio_String_t** _result) {
    try {
        *_result = new std::string(OIIO::ImageBufAlgo::computePixelHashSHA1(*src, *extrainfo, roi, blocksize, nthreads));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_crop(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, oiio_ROI_t roi, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::crop(*dst, *src, roi, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageBufAlgo_channels(oiio_ImageBuf_t* dst, oiio_ImageBuf_t const* src, int nchannels, oiio_CspanI32_t* channelorder, oiio_CspanF32_t* channelvalues, oiio_CspanString_t* newchannelnames, bool shuffle_channel_names, int nthreads, bool* _result) {
    try {
        *_result = OIIO::ImageBufAlgo::channels(*dst, *src, nchannels, *channelorder, *channelvalues, *newchannelnames, shuffle_channel_names, nthreads);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCacheSharedPtr_ctor(oiio_ImageCache_t* ptr, oiio_ImageCacheSharedPtr_t** _result) {
    try {
        *_result = new std::shared_ptr<OIIO::ImageCache>(bblext::ImageCacheSharedPtr_ctor(ptr));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_attribute(oiio_ImageCache_t* _this, char const* name, oiio_TypeDesc_t type, void const* data, bool* _result) {
    try {
        *_result = bblext::ImageCache_attribute(*_this, name, type, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageCache_getattribute(oiio_ImageCache_t const* _this, char const* name, oiio_TypeDesc_t type, void* data, bool* _result) {
    try {
        *_result = bblext::ImageCache_getattribute(*_this, name, type, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_open_with_ioproxy(char const* filename, oiio_ImageSpec_t const* spec, oiio_IOProxy_t* ioproxy, oiio_ImageInputPtr_t** _result) {
    try {
        *_result = new OIIO::ImageInput::unique_ptr(bblext::ImageInput_open_with_ioproxy(filename, spec, ioproxy));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_open(oiio_ImageInput_t* _this, char const* filename, oiio_ImageSpec_t* spec, bool* _result) {
    try {
        *_result = bblext::ImageInput_open(*_this, filename, *spec);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_open_with_config(oiio_ImageInput_t* _this, char const* filename, oiio_ImageSpec_t* spec, oiio_ImageSpec_t const* config, bool* _result) {
    try {
        *_result = bblext::ImageInput_open_with_config(*_this, filename, *spec, *config);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_create_with_ioproxy(char const* filename, bool doopen, oiio_ImageSpec_t const* config, oiio_IOProxy_t* ioproxy, char const* plugin_searchpath, oiio_ImageInputPtr_t** _result) {
    try {
        *_result = new OIIO::ImageInput::unique_ptr(bblext::ImageInput_create_with_ioproxy(filename, doopen, config, ioproxy, plugin_searchpath));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_supports(oiio_ImageInput_t const* _this, char const* feature, int* _result) {
    try {
        *_result = bblext::ImageInput_supports(*_this, feature);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageInput_valid_file(oiio_ImageInput_t const* _this, char const* filename, bool* _result) {
    try {
        *_result = bblext::ImageInput_valid_file(*_this, filename);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_create(char const* filename, oiio_IOProxy_t* ioproxy, char const* plugin_searchpath, oiio_ImageOutputPtr_t** _result) {
    try {
        *_result = new OIIO::ImageOutput::unique_ptr(bblext::ImageOutput_create(filename, ioproxy, plugin_searchpath));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_supports(oiio_ImageOutput_t const* _this, char const* feature, int* _result) {
    try {
        *_result = bblext::ImageOutput_supports(*_this, feature);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_open(oiio_ImageOutput_t* _this, char const* filename, oiio_ImageSpec_t const* spec, unsigned int openmode, bool* _result) {
    try {
        *_result = bblext::ImageOutput_open(*_this, filename, *spec, static_cast<OIIO::ImageOutput::OpenMode>(openmode));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageOutput_open_multi_subimage(oiio_ImageOutput_t* _this, char const* filename, int num_subimages, oiio_ImageSpec_t const* specs, bool* _result) {
    try {
        *_result = bblext::ImageOutput_open_multi_subimage(*_this, filename, num_subimages, specs);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_roi_union(oiio_ROI_t const* A, oiio_ROI_t const* B, oiio_ROI_t* _result) {
    *_result = OIIO::roi_union(*A, *B);
    return 0;
}

int oiio_roi_intersection(oiio_ROI_t const* A, oiio_ROI_t const* B, oiio_ROI_t* _result) {
    *_result = OIIO::roi_intersection(*A, *B);
    return 0;
}

int oiio_ImageSpec_set_format_with_typename(oiio_ImageSpec_t* _this, char const* fmt) {
    try {
        bblext::ImageSpec_set_format_with_typename(*_this, fmt);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_attribute(oiio_ImageSpec_t* _this, char const* name, oiio_TypeDesc_t type, void const* data) {
    try {
        bblext::ImageSpec_attribute(*_this, name, type, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_erase_attribute(oiio_ImageSpec_t* _this, char const* name, oiio_TypeDesc_t search_type, bool casesensitive) {
    try {
        bblext::ImageSpec_erase_attribute(*_this, name, search_type, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_find_attribute(oiio_ImageSpec_t* _this, char const* name, oiio_TypeDesc_t type, bool casesensitive, oiio_ParamValue_t** _result) {
    try {
        *_result = bblext::ImageSpec_find_attribute(*_this, name, type, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_find_attribute_const(oiio_ImageSpec_t const* _this, char const* name, oiio_TypeDesc_t type, bool casesensitive, oiio_ParamValue_t const** _result) {
    try {
        *_result = bblext::ImageSpec_find_attribute_const(*_this, name, type, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_getattributetype(oiio_ImageSpec_t const* _this, char const* name, bool casesensitive, oiio_TypeDesc_t* _result) {
    try {
        *_result = bblext::ImageSpec_getattributetype(*_this, name, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_getattribute(oiio_ImageSpec_t const* _this, char const* name, oiio_TypeDesc_t type, void* value, bool casesensitive, bool* _result) {
    try {
        *_result = bblext::ImageSpec_getattribute(*_this, name, type, value, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_decode_compression_metadata(oiio_ImageSpec_t const* _this, char const* name, int defaultqual, char const** compression, long long* compression_len, int* compression_quality) {
    try {
        bblext::ImageSpec_decode_compression_metadata(*_this, name, defaultqual, compression, compression_len, compression_quality);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_channel_name(oiio_ImageSpec_t const* _this, int chan, char const** name, long long* len) {
    try {
        bblext::ImageSpec_channel_name(*_this, chan, name, len);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_channelindex(oiio_ImageSpec_t const* _this, char const* name, int* _result) {
    try {
        *_result = bblext::ImageSpec_channelindex(*_this, name);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_x(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_x(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_x(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_x(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_y(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_y(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_y(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_y(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_z(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_z(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_z(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_z(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_width(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_width(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_width(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_width(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_height(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_height(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_height(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_height(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_depth(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_depth(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_depth(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_depth(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_full_x(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_full_x(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_full_x(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_full_x(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_full_y(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_full_y(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_full_y(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_full_y(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_full_z(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_full_z(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_full_z(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_full_z(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_full_width(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_full_width(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_full_width(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_full_width(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_full_height(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_full_height(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_full_height(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_full_height(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_full_depth(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_full_depth(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_full_depth(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_full_depth(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_tile_width(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_tile_width(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_tile_width(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_tile_width(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_tile_height(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_tile_height(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_tile_height(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_tile_height(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_tile_depth(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_tile_depth(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_tile_depth(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_tile_depth(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_nchannels(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_nchannels(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_nchannels(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_nchannels(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_format_basetype(oiio_ImageSpec_t const* self, unsigned char* _result) {
    try {
        *_result = bblext::ImageSpec_get_format_basetype(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_format_basetype(oiio_ImageSpec_t* self, unsigned char value) {
    try {
        bblext::ImageSpec_set_format_basetype(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_channelformats(oiio_ImageSpec_t* self, oiio_VecTypeDesc_t* value) {
    try {
        bblext::ImageSpec_set_channelformats(*self, *value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_alpha_channel(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_alpha_channel(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_alpha_channel(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_alpha_channel(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_z_channel(oiio_ImageSpec_t const* self, int* _result) {
    try {
        *_result = bblext::ImageSpec_get_z_channel(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_z_channel(oiio_ImageSpec_t* self, int value) {
    try {
        bblext::ImageSpec_set_z_channel(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_get_deep(oiio_ImageSpec_t const* self, bool* _result) {
    try {
        *_result = bblext::ImageSpec_get_deep(*self);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_set_deep(oiio_ImageSpec_t* self, bool value) {
    try {
        bblext::ImageSpec_set_deep(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_clear_and_reserve_channelformats(oiio_ImageSpec_t* self, size_t size) {
    try {
        bblext::ImageSpec_clear_and_reserve_channelformats(*self, size);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_push_channelformat(oiio_ImageSpec_t* self, oiio_TypeDesc_t value) {
    try {
        bblext::ImageSpec_push_channelformat(*self, value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_clear_and_reserve_channelnames(oiio_ImageSpec_t* self, size_t size) {
    try {
        bblext::ImageSpec_clear_and_reserve_channelnames(*self, size);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ImageSpec_push_channelname(oiio_ImageSpec_t* self, oiio_String_t const* value) {
    try {
        bblext::ImageSpec_push_channelname(*self, *value);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValue_ctor(oiio_ustring_t const* name, oiio_TypeDesc_t type, int nvalues, unsigned int interp, void const* value, bool copy, oiio_ParamValue_t** _result) {
    try {
        *_result = new OIIO::ParamValue(bblext::ParamValue_ctor(*name, type, nvalues, static_cast<OIIO::ParamValue::Interp>(interp), value, copy));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_find(oiio_ParamValueList_t* _this, char const* name, oiio_TypeDesc_t type, bool casesensitive, oiio_ParamValue_t** _result) {
    try {
        *_result = bblext::ParamValueList_find(*_this, name, type, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_find_const(oiio_ParamValueList_t const* _this, char const* name, oiio_TypeDesc_t type, bool casesensitive, oiio_ParamValue_t const** _result) {
    try {
        *_result = bblext::ParamValueList_find_const(*_this, name, type, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_get_int(oiio_ParamValueList_t const* _this, char const* name, int defaultval, bool casesensitive, bool convert, int* _result) {
    try {
        *_result = bblext::ParamValueList_get_int(*_this, name, defaultval, casesensitive, convert);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_get_float(oiio_ParamValueList_t const* _this, char const* name, float defaultval, bool casesensitive, bool convert, float* _result) {
    try {
        *_result = bblext::ParamValueList_get_float(*_this, name, defaultval, casesensitive, convert);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_get_string(oiio_ParamValueList_t const* _this, char const* name, char const* defaultval, bool casesensitive, bool convert, char const** result, long long* len) {
    try {
        bblext::ParamValueList_get_string(*_this, name, defaultval, casesensitive, convert, result, len);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_remove(oiio_ParamValueList_t* _this, char const* name, oiio_TypeDesc_t type, bool casesensitive) {
    try {
        bblext::ParamValueList_remove(*_this, name, type, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_contains(oiio_ParamValueList_t* _this, char const* name, oiio_TypeDesc_t type, bool casesensitive, bool* _result) {
    try {
        *_result = bblext::ParamValueList_contains(*_this, name, type, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_attribute(oiio_ParamValueList_t* _this, char const* name, oiio_TypeDesc_t type, int nvalues, void const* data) {
    try {
        bblext::ParamValueList_attribute(*_this, name, type, nvalues, data);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_getattributetype(oiio_ParamValueList_t const* _this, char const* name, bool casesensitive, oiio_TypeDesc_t* _result) {
    try {
        *_result = bblext::ParamValueList_getattributetype(*_this, name, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_ParamValueList_getattribute(oiio_ParamValueList_t const* _this, char const* name, oiio_TypeDesc_t type, void* value, bool casesensitive, bool* _result) {
    try {
        *_result = bblext::ParamValueList_getattribute(*_this, name, type, value, casesensitive);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TextureSystem_create(bool shared, oiio_ImageCacheSharedPtr_t* image_cache, oiio_TextureSystemSharedPtr_t** _result) {
    try {
        *_result = new std::shared_ptr<OIIO::TextureSystem>(bblext::TextureSystem_create(shared, image_cache));
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TextureSystem_texture_handle(oiio_TextureSystemSharedPtr_t* self, oiio_ustring_t* file_name, oiio_Perthread_t* per_thread, oiio_TextureHandle_t** _result) {
    try {
        *_result = bblext::TextureSystem_texture_handle(*self, *file_name, per_thread);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TextureSystem_texture(oiio_TextureSystemSharedPtr_t* self, oiio_TextureHandle_t* texture_handle, oiio_Perthread_t* per_thread, oiio_TextureOpt_v2_t* options, float s, float t, float ds_dx, float dt_dx, float ds_dy, float dt_dy, int channel_count, float* result, float* d_result_ds, float* d_result_dt, bool* _result) {
    try {
        *_result = bblext::TextureSystem_texture(*self, texture_handle, per_thread, *options, s, t, ds_dx, dt_dx, ds_dy, dt_dy, channel_count, result, d_result_ds, d_result_dt);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TextureSystem_texture_multi(oiio_TextureSystemSharedPtr_t* self, oiio_TextureHandle_t* texture_handle, oiio_Perthread_t* per_thread, oiio_TextureOptBatch_v1_t* options, uint64_t mask, float const* s, float const* t, float const* ds_dx, float const* dt_dx, float const* ds_dy, float const* dt_dy, int channel_count, float* result, float* d_result_ds, float* d_result_dt, bool* _result) {
    try {
        *_result = bblext::TextureSystem_texture_multi(*self, texture_handle, per_thread, *options, mask, s, t, ds_dx, dt_dx, ds_dy, dt_dy, channel_count, result, d_result_ds, d_result_dt);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TextureSystem_make_texture_options(int first_channel, int sub_image, char const* sub_image_name, uint8_t s_wrap, uint8_t t_wrap, uint8_t mip_mode, uint8_t interpolation_mode, int anisotropic_samples, bool conservative_filter, float s_blur, float t_blur, float s_width, float t_width, float fill, float* missing_color, float random, uint8_t r_wrap, float r_blur, float r_width, oiio_TextureOpt_v2_t** _result) {
    try {
        *_result = bblext::TextureSystem_make_texture_options(first_channel, sub_image, sub_image_name, static_cast<OIIO::TextureOpt::Wrap>(s_wrap), static_cast<OIIO::TextureOpt::Wrap>(t_wrap), static_cast<OIIO::TextureOpt::MipMode>(mip_mode), static_cast<OIIO::TextureOpt::InterpMode>(interpolation_mode), anisotropic_samples, conservative_filter, s_blur, t_blur, s_width, t_width, fill, missing_color, random, static_cast<OIIO::TextureOpt::Wrap>(r_wrap), r_blur, r_width);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TextureSystem_make_texture_batch_options(int first_channel, int sub_image, char const* sub_image_name, uint8_t s_wrap, uint8_t t_wrap, uint8_t mip_mode, uint8_t interpolation_mode, int anisotropic_samples, bool conservative_filter, float* s_blur, float* t_blur, float* s_width, float* t_width, float fill, float* missing_color, float* random, uint8_t r_wrap, float* r_blur, float* r_width, oiio_TextureOptBatch_v1_t** _result) {
    try {
        *_result = bblext::TextureSystem_make_texture_batch_options(first_channel, sub_image, sub_image_name, static_cast<OIIO::TextureOpt::Wrap>(s_wrap), static_cast<OIIO::TextureOpt::Wrap>(t_wrap), static_cast<OIIO::TextureOpt::MipMode>(mip_mode), static_cast<OIIO::TextureOpt::InterpMode>(interpolation_mode), anisotropic_samples, conservative_filter, s_blur, t_blur, s_width, t_width, fill, missing_color, random, static_cast<OIIO::TextureOpt::Wrap>(r_wrap), r_blur, r_width);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

int oiio_TypeDesc_fromstring(oiio_TypeDesc_t* _this, char const* typestring, size_t* _result) {
    try {
        *_result = bblext::TypeDesc_fromstring(*_this, typestring);
        return 0;
    } catch (std::exception& e) {
        _bbl_error_message = e.what();
        return 1;
    }
}

} // extern "C"
