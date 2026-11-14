// mcpplibs.mwrap.libjpeg_turbo — libjpeg-turbo's TurboJPEG API (<turbojpeg.h>) as a C++ module.
// Every exported global is the upstream name, unchanged. What the header gives as a macro or as a
// constant with internal linkage cannot be exported as it stands; each is adapted under its own
// name in mcpplibs::mwrap::libjpeg_turbo, with the header's value.
// Written by tools/surface.py from the header (tools/check_exports.py holds the two together).
module;
#include <turbojpeg.h>

// The macros adapted below, out of the way of the names they are adapted under.
#undef TURBOJPEG_VERSION_NUMBER
#undef TJ_NUMINIT
#undef TJ_NUMSAMP
#undef TJ_NUMPF
#undef TJ_NUMCS
#undef TJ_NUMERR
#undef TJ_NUMXOP
#undef TJXOPT_PERFECT
#undef TJXOPT_TRIM
#undef TJXOPT_CROP
#undef TJXOPT_GRAY
#undef TJXOPT_NOOUTPUT
#undef TJXOPT_PROGRESSIVE
#undef TJXOPT_COPYNONE
#undef TJXOPT_ARITHMETIC
#undef TJXOPT_OPTIMIZE
#undef NUMSUBOPT
#undef TJ_444
#undef TJ_422
#undef TJ_420
#undef TJ_411
#undef TJ_GRAYSCALE
#undef TJ_BGR
#undef TJFLAG_BOTTOMUP
#undef TJ_BOTTOMUP
#undef TJFLAG_FORCEMMX
#undef TJ_FORCEMMX
#undef TJFLAG_FORCESSE
#undef TJ_FORCESSE
#undef TJFLAG_FORCESSE2
#undef TJ_FORCESSE2
#undef TJ_ALPHAFIRST
#undef TJFLAG_FORCESSE3
#undef TJ_FORCESSE3
#undef TJFLAG_FASTUPSAMPLE
#undef TJ_FASTUPSAMPLE
#undef TJ_YUV
#undef TJFLAG_NOREALLOC
#undef TJFLAG_FASTDCT
#undef TJFLAG_ACCURATEDCT
#undef TJFLAG_STOPONWARNING
#undef TJFLAG_PROGRESSIVE
#undef TJFLAG_LIMITSCANS
#undef TJSCALED
#undef tj3Init
#undef TJPAD

export module mcpplibs.mwrap.libjpeg_turbo;

// enumerations
export using ::TJINIT;
export using ::TJSAMP;
export using ::TJPF;
export using ::TJCS;
export using ::TJPARAM;
export using ::TJERR;
export using ::TJXOP;

// enumerators
export using ::TJINIT_COMPRESS;
export using ::TJINIT_DECOMPRESS;
export using ::TJINIT_TRANSFORM;
export using ::TJSAMP_444;
export using ::TJSAMP_422;
export using ::TJSAMP_420;
export using ::TJSAMP_GRAY;
export using ::TJSAMP_440;
export using ::TJSAMP_411;
export using ::TJSAMP_441;
export using ::TJSAMP_410;
export using ::TJSAMP_24;
export using ::TJSAMP_UNKNOWN;
export using ::TJPF_RGB;
export using ::TJPF_BGR;
export using ::TJPF_RGBX;
export using ::TJPF_BGRX;
export using ::TJPF_XBGR;
export using ::TJPF_XRGB;
export using ::TJPF_GRAY;
export using ::TJPF_RGBA;
export using ::TJPF_BGRA;
export using ::TJPF_ABGR;
export using ::TJPF_ARGB;
export using ::TJPF_CMYK;
export using ::TJPF_UNKNOWN;
export using ::TJCS_RGB;
export using ::TJCS_YCbCr;
export using ::TJCS_GRAY;
export using ::TJCS_CMYK;
export using ::TJCS_YCCK;
export using ::TJCS_DEFAULT;
export using ::TJPARAM_STOPONWARNING;
export using ::TJPARAM_BOTTOMUP;
export using ::TJPARAM_NOREALLOC;
export using ::TJPARAM_QUALITY;
export using ::TJPARAM_SUBSAMP;
export using ::TJPARAM_JPEGWIDTH;
export using ::TJPARAM_JPEGHEIGHT;
export using ::TJPARAM_PRECISION;
export using ::TJPARAM_COLORSPACE;
export using ::TJPARAM_FASTUPSAMPLE;
export using ::TJPARAM_FASTDCT;
export using ::TJPARAM_OPTIMIZE;
export using ::TJPARAM_PROGRESSIVE;
export using ::TJPARAM_SCANLIMIT;
export using ::TJPARAM_ARITHMETIC;
export using ::TJPARAM_LOSSLESS;
export using ::TJPARAM_LOSSLESSPSV;
export using ::TJPARAM_LOSSLESSPT;
export using ::TJPARAM_RESTARTBLOCKS;
export using ::TJPARAM_RESTARTROWS;
export using ::TJPARAM_XDENSITY;
export using ::TJPARAM_YDENSITY;
export using ::TJPARAM_DENSITYUNITS;
export using ::TJPARAM_MAXMEMORY;
export using ::TJPARAM_MAXPIXELS;
export using ::TJPARAM_SAVEMARKERS;
export using ::TJERR_WARNING;
export using ::TJERR_FATAL;
export using ::TJXOP_NONE;
export using ::TJXOP_HFLIP;
export using ::TJXOP_VFLIP;
export using ::TJXOP_TRANSPOSE;
export using ::TJXOP_TRANSVERSE;
export using ::TJXOP_ROT90;
export using ::TJXOP_ROT180;
export using ::TJXOP_ROT270;

// structures and the handle
export using ::tjscalingfactor;
export using ::tjregion;
export using ::tjtransform;
export using ::tjhandle;

// functions
export using ::tj3InitVersion;
export using ::tj3Destroy;
export using ::tj3GetErrorStr;
export using ::tj3GetErrorCode;
export using ::tj3Set;
export using ::tj3Get;
export using ::tj3Alloc;
export using ::tj3Free;
export using ::tj3JPEGBufSize;
export using ::tj3YUVBufSize;
export using ::tj3YUVPlaneSize;
export using ::tj3YUVPlaneWidth;
export using ::tj3YUVPlaneHeight;
export using ::tj3SetICCProfile;
export using ::tj3Compress8;
export using ::tj3Compress12;
export using ::tj3Compress16;
export using ::tj3CompressFromYUVPlanes8;
export using ::tj3CompressFromYUV8;
export using ::tj3EncodeYUVPlanes8;
export using ::tj3EncodeYUV8;
export using ::tj3DecompressHeader;
export using ::tj3GetICCProfile;
export using ::tj3GetScalingFactors;
export using ::tj3SetScalingFactor;
export using ::tj3SetCroppingRegion;
export using ::tj3Decompress8;
export using ::tj3Decompress12;
export using ::tj3Decompress16;
export using ::tj3DecompressToYUVPlanes8;
export using ::tj3DecompressToYUV8;
export using ::tj3DecodeYUVPlanes8;
export using ::tj3DecodeYUV8;
export using ::tj3TransformBufSize;
export using ::tj3Transform;
export using ::tj3LoadImage8;
export using ::tj3LoadImage12;
export using ::tj3LoadImage16;
export using ::tj3SaveImage8;
export using ::tj3SaveImage12;
export using ::tj3SaveImage16;
export using ::TJBUFSIZE;
export using ::tjCompress;
export using ::tjDecompress;
export using ::tjDecompressHeader;
export using ::tjDestroy;
export using ::tjGetErrorStr;
export using ::tjInitCompress;
export using ::tjInitDecompress;
export using ::TJBUFSIZEYUV;
export using ::tjDecompressHeader2;
export using ::tjDecompressToYUV;
export using ::tjEncodeYUV;
export using ::tjAlloc;
export using ::tjBufSize;
export using ::tjBufSizeYUV;
export using ::tjCompress2;
export using ::tjDecompress2;
export using ::tjEncodeYUV2;
export using ::tjFree;
export using ::tjGetScalingFactors;
export using ::tjInitTransform;
export using ::tjTransform;
export using ::tjBufSizeYUV2;
export using ::tjCompressFromYUV;
export using ::tjCompressFromYUVPlanes;
export using ::tjDecodeYUV;
export using ::tjDecodeYUVPlanes;
export using ::tjDecompressHeader3;
export using ::tjDecompressToYUV2;
export using ::tjDecompressToYUVPlanes;
export using ::tjEncodeYUV3;
export using ::tjEncodeYUVPlanes;
export using ::tjPlaneHeight;
export using ::tjPlaneSizeYUV;
export using ::tjPlaneWidth;
export using ::tjGetErrorCode;
export using ::tjGetErrorStr2;
export using ::tjLoadImage;
export using ::tjSaveImage;

export namespace mcpplibs::mwrap::libjpeg_turbo {

// the header's constant macros
inline constexpr int TURBOJPEG_VERSION_NUMBER = 3002000;
inline constexpr int TJ_NUMINIT = 3;
inline constexpr int TJ_NUMSAMP = 9;
inline constexpr int TJ_NUMPF = 12;
inline constexpr int TJ_NUMCS = 5;
inline constexpr int TJ_NUMERR = 2;
inline constexpr int TJ_NUMXOP = 8;
inline constexpr int TJXOPT_PERFECT = (1 << 0);
inline constexpr int TJXOPT_TRIM = (1 << 1);
inline constexpr int TJXOPT_CROP = (1 << 2);
inline constexpr int TJXOPT_GRAY = (1 << 3);
inline constexpr int TJXOPT_NOOUTPUT = (1 << 4);
inline constexpr int TJXOPT_PROGRESSIVE = (1 << 5);
inline constexpr int TJXOPT_COPYNONE = (1 << 6);
inline constexpr int TJXOPT_ARITHMETIC = (1 << 7);
inline constexpr int TJXOPT_OPTIMIZE = (1 << 8);
inline constexpr int NUMSUBOPT = TJ_NUMSAMP;
inline constexpr int TJ_444 = TJSAMP_444;
inline constexpr int TJ_422 = TJSAMP_422;
inline constexpr int TJ_420 = TJSAMP_420;
inline constexpr int TJ_411 = TJSAMP_420;
inline constexpr int TJ_GRAYSCALE = TJSAMP_GRAY;
inline constexpr int TJ_BGR = 1;
inline constexpr int TJFLAG_BOTTOMUP = 2;
inline constexpr int TJ_BOTTOMUP = TJFLAG_BOTTOMUP;
inline constexpr int TJFLAG_FORCEMMX = 8;
inline constexpr int TJ_FORCEMMX = TJFLAG_FORCEMMX;
inline constexpr int TJFLAG_FORCESSE = 16;
inline constexpr int TJ_FORCESSE = TJFLAG_FORCESSE;
inline constexpr int TJFLAG_FORCESSE2 = 32;
inline constexpr int TJ_FORCESSE2 = TJFLAG_FORCESSE2;
inline constexpr int TJ_ALPHAFIRST = 64;
inline constexpr int TJFLAG_FORCESSE3 = 128;
inline constexpr int TJ_FORCESSE3 = TJFLAG_FORCESSE3;
inline constexpr int TJFLAG_FASTUPSAMPLE = 256;
inline constexpr int TJ_FASTUPSAMPLE = TJFLAG_FASTUPSAMPLE;
inline constexpr int TJ_YUV = 512;
inline constexpr int TJFLAG_NOREALLOC = 1024;
inline constexpr int TJFLAG_FASTDCT = 2048;
inline constexpr int TJFLAG_ACCURATEDCT = 4096;
inline constexpr int TJFLAG_STOPONWARNING = 8192;
inline constexpr int TJFLAG_PROGRESSIVE = 16384;
inline constexpr int TJFLAG_LIMITSCANS = 32768;

// the header's tables (static const there)
inline constexpr int tjMCUWidth[TJ_NUMSAMP] = { 8, 16, 16, 8, 8, 32, 8, 32, 16 };
inline constexpr int tjMCUHeight[TJ_NUMSAMP] = { 8, 8, 16, 8, 16, 8, 32, 16, 32 };
inline constexpr int tjRedOffset[TJ_NUMPF] = { 0, 2, 0, 2, 3, 1, -1, 0, 2, 3, 1, -1 };
inline constexpr int tjGreenOffset[TJ_NUMPF] = { 1, 1, 1, 1, 2, 2, -1, 1, 1, 2, 2, -1 };
inline constexpr int tjBlueOffset[TJ_NUMPF] = { 2, 0, 2, 0, 1, 3, -1, 2, 0, 1, 3, -1 };
inline constexpr int tjAlphaOffset[TJ_NUMPF] = { -1, -1, -1, -1, -1, -1, -1, 3, 3, 0, 0, -1 };
inline constexpr int tjPixelSize[TJ_NUMPF] = { 3, 3, 4, 4, 4, 4, 1, 4, 4, 4, 4, 4 };
inline constexpr tjregion TJUNCROPPED = { 0, 0, 0, 0 };
inline constexpr tjscalingfactor TJUNSCALED = { 1, 1 };

// the header's macros that take arguments
constexpr int TJSCALED(int dimension, tjscalingfactor scalingFactor) {
    return (dimension * scalingFactor.num + scalingFactor.denom - 1) / scalingFactor.denom;
}
inline tjhandle tj3Init(int initType) { return ::tj3InitVersion(initType, TURBOJPEG_VERSION_NUMBER); }
constexpr int TJPAD(int width) { return (width + 3) & (~3); }

}  // namespace mcpplibs::mwrap::libjpeg_turbo
