// The TurboJPEG API through the module alone: upstream's test image decoded to
// the pixels upstream's own regression test expects, a picture compressed and
// read back, and a lossless transform.
#include <gtest/gtest.h>
#include <spng.h>

import std;
import mcpplibs.mwrap.libjpeg_turbo;

namespace {

namespace jpeg = mcpplibs::mwrap::libjpeg_turbo;

struct Handle {
    tjhandle handle;
    explicit Handle(int kind) : handle(jpeg::tj3Init(kind)) {}
    ~Handle() { tj3Destroy(handle); }
};

std::vector<unsigned char> bytes_of(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// upstream/libjpeg-turbo/testimages, beside this file's directory.
std::filesystem::path test_images() {
    return std::filesystem::path(std::source_location::current().file_name()).parent_path().parent_path() / "upstream/libjpeg-turbo/testimages";
}

// MD5 (RFC 1321), as hexadecimal: what upstream's regression tests compare by.
std::string md5(std::span<const unsigned char> message) {
    static constexpr std::array<std::uint32_t, 64> shifts{7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 5, 9,  14, 20, 5, 9,
                                                         14, 20, 5, 9,  14, 20, 5, 9,  14, 20, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
                                                         4, 11, 16, 23, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};
    std::array<std::uint32_t, 64> sines{};
    for (std::size_t index = 0; index < 64; ++index)
        sines[index] = static_cast<std::uint32_t>(std::floor(std::abs(std::sin(static_cast<double>(index + 1))) * 4294967296.0));
    std::vector<unsigned char> padded(message.begin(), message.end());
    padded.push_back(0x80);
    while (padded.size() % 64 != 56) padded.push_back(0);
    const std::uint64_t bits = static_cast<std::uint64_t>(message.size()) * 8;
    for (int byte = 0; byte < 8; ++byte) padded.push_back(static_cast<unsigned char>(bits >> (8 * byte)));
    std::array<std::uint32_t, 4> state{0x67452301u, 0xefcdab89u, 0x98badcfeu, 0x10325476u};
    for (std::size_t block = 0; block < padded.size(); block += 64) {
        std::array<std::uint32_t, 16> words{};
        for (std::size_t index = 0; index < 16; ++index)
            for (std::size_t byte = 0; byte < 4; ++byte) words[index] |= static_cast<std::uint32_t>(padded[block + index * 4 + byte]) << (8 * byte);
        auto [first, second, third, fourth] = state;
        for (std::uint32_t step = 0; step < 64; ++step) {
            std::uint32_t mixed = 0, word = 0;
            if (step < 16) {
                mixed = (second & third) | (~second & fourth);
                word = step;
            } else if (step < 32) {
                mixed = (fourth & second) | (~fourth & third);
                word = (5 * step + 1) % 16;
            } else if (step < 48) {
                mixed = second ^ third ^ fourth;
                word = (3 * step + 5) % 16;
            } else {
                mixed = third ^ (second | ~fourth);
                word = (7 * step) % 16;
            }
            mixed += first + sines[step] + words[word];
            first = fourth;
            fourth = third;
            third = second;
            second += std::rotl(mixed, static_cast<int>(shifts[step]));
        }
        state[0] += first;
        state[1] += second;
        state[2] += third;
        state[3] += fourth;
    }
    std::string out;
    for (const std::uint32_t part : state)
        for (int byte = 0; byte < 4; ++byte) out += std::format("{:02x}", (part >> (8 * byte)) & 0xffu);
    return out;
}

// A picture with something in it: two slopes and a disc.
std::vector<unsigned char> painted(int width, int height) {
    std::vector<unsigned char> pixels(static_cast<std::size_t>(width) * height * 3);
    for (int row = 0; row < height; ++row)
        for (int column = 0; column < width; ++column) {
            const bool inside = (column - width / 2) * (column - width / 2) + (row - height / 2) * (row - height / 2) < height * height / 9;
            unsigned char* pixel = &pixels[(static_cast<std::size_t>(row) * width + column) * 3];
            pixel[0] = static_cast<unsigned char>(column * 255 / (width - 1));
            pixel[1] = static_cast<unsigned char>(row * 255 / (height - 1));
            pixel[2] = inside ? 220 : 40;
        }
    return pixels;
}

}  // namespace

TEST(Md5, TheReferenceValues) {
    EXPECT_EQ(md5({}), "d41d8cd98f00b204e9800998ecf8427e");
    const std::string_view text = "The quick brown fox jumps over the lazy dog";
    EXPECT_EQ(md5(std::span(reinterpret_cast<const unsigned char*>(text.data()), text.size())), "9e107d9d372bb6826bd81d3542a419d6");
}

// upstream's CMakeLists.txt: `example decompress testorig.jpg out.ppm` is compared with
// MD5_PPM_EXAMPLE_DECOMPRESS (the 8-bit value) — the image decoded with the library's defaults, as a binary PPM.
TEST(Decompress, UpstreamsTestImageGivesUpstreamsExpectedPixels) {
    const auto file = bytes_of(test_images() / "testorig.jpg");
    ASSERT_FALSE(file.empty());
    Handle decoder(TJINIT_DECOMPRESS);
    ASSERT_NE(decoder.handle, nullptr);
    ASSERT_EQ(tj3DecompressHeader(decoder.handle, file.data(), file.size()), 0) << tj3GetErrorStr(decoder.handle);
    const int width = tj3Get(decoder.handle, TJPARAM_JPEGWIDTH), height = tj3Get(decoder.handle, TJPARAM_JPEGHEIGHT);
    EXPECT_EQ(width, 227);
    EXPECT_EQ(height, 149);
    EXPECT_EQ(tj3Get(decoder.handle, TJPARAM_SUBSAMP), TJSAMP_420);
    EXPECT_EQ(tj3Get(decoder.handle, TJPARAM_PRECISION), 8);
    const std::string header = std::format("P6\n{} {}\n255\n", width, height);
    std::vector<unsigned char> image(header.begin(), header.end());
    image.resize(header.size() + static_cast<std::size_t>(width) * height * jpeg::tjPixelSize[TJPF_RGB]);
    ASSERT_EQ(tj3Decompress8(decoder.handle, file.data(), file.size(), image.data() + header.size(), 0, TJPF_RGB), 0) << tj3GetErrorStr(decoder.handle);
    EXPECT_EQ(md5(image), "dea1d7bbc37e39adf628342c86096641");
}

TEST(Compress, APictureComesBackCloseAndTheBytesAreTheSameEverywhere) {
    constexpr int width = 96, height = 64;
    const auto pixels = painted(width, height);
    Handle encoder(TJINIT_COMPRESS);
    ASSERT_NE(encoder.handle, nullptr);
    ASSERT_EQ(tj3Set(encoder.handle, TJPARAM_QUALITY, 90), 0);
    ASSERT_EQ(tj3Set(encoder.handle, TJPARAM_SUBSAMP, TJSAMP_444), 0);
    unsigned char* written = nullptr;
    std::size_t size = 0;
    ASSERT_EQ(tj3Compress8(encoder.handle, pixels.data(), width, 0, height, TJPF_RGB, &written, &size), 0) << tj3GetErrorStr(encoder.handle);
    ASSERT_GT(size, 100u);
    EXPECT_LE(size, tj3JPEGBufSize(width, height, TJSAMP_444));
    // No SIMD and whole numbers throughout the default path: the file is the same on every platform.
    EXPECT_EQ(md5(std::span(written, size)), "c76e07ee56510ca3551bbf2f082fbc8e");

    Handle decoder(TJINIT_DECOMPRESS);
    ASSERT_EQ(tj3DecompressHeader(decoder.handle, written, size), 0);
    EXPECT_EQ(tj3Get(decoder.handle, TJPARAM_JPEGWIDTH), width);
    EXPECT_EQ(tj3Get(decoder.handle, TJPARAM_SUBSAMP), TJSAMP_444);
    std::vector<unsigned char> back(pixels.size());
    ASSERT_EQ(tj3Decompress8(decoder.handle, written, size, back.data(), 0, TJPF_RGB), 0);
    int worst = 0;
    for (std::size_t index = 0; index < pixels.size(); ++index) worst = std::max(worst, std::abs(int(pixels[index]) - int(back[index])));
    EXPECT_LE(worst, 40);  // the disc's hard edge rings
    EXPECT_EQ(md5(back), "5e4ecc939a5e1e59462303dcfc843ddb");

    // Half size, in another pixel order with a fourth byte.
    const tjscalingfactor half{1, 2};
    ASSERT_EQ(tj3SetScalingFactor(decoder.handle, half), 0);
    const int scaled_width = jpeg::TJSCALED(width, half), scaled_height = jpeg::TJSCALED(height, half);
    EXPECT_EQ(scaled_width, 48);
    std::vector<unsigned char> small(static_cast<std::size_t>(scaled_width) * scaled_height * jpeg::tjPixelSize[TJPF_BGRA]);
    ASSERT_EQ(tj3Decompress8(decoder.handle, written, size, small.data(), 0, TJPF_BGRA), 0);
    EXPECT_EQ(small[jpeg::tjAlphaOffset[TJPF_BGRA]], 255);
    EXPECT_NEAR(small[jpeg::tjBlueOffset[TJPF_BGRA]], 40, 12);
    tj3Free(written);
}

TEST(Transform, AQuarterTurnAndBackWithoutDecodingKeepsEveryPixel) {
    constexpr int width = 64, height = 32;
    const auto pixels = painted(width, height);
    Handle encoder(TJINIT_COMPRESS);
    ASSERT_EQ(tj3Set(encoder.handle, TJPARAM_QUALITY, 85), 0);
    ASSERT_EQ(tj3Set(encoder.handle, TJPARAM_SUBSAMP, TJSAMP_444), 0);
    unsigned char* written = nullptr;
    std::size_t size = 0;
    ASSERT_EQ(tj3Compress8(encoder.handle, pixels.data(), width, 0, height, TJPF_RGB, &written, &size), 0);

    Handle turner(TJINIT_TRANSFORM);
    tjtransform turn{};
    turn.op = TJXOP_ROT90;
    turn.options = jpeg::TJXOPT_PERFECT;
    unsigned char* turned = nullptr;
    std::size_t turned_size = 0;
    ASSERT_EQ(tj3Transform(turner.handle, written, size, 1, &turned, &turned_size, &turn), 0) << tj3GetErrorStr(turner.handle);

    // Turned back: the coefficients are where they were, so the picture decodes to the very same pixels.
    turn.op = TJXOP_ROT270;
    unsigned char* restored = nullptr;
    std::size_t restored_size = 0;
    ASSERT_EQ(tj3Transform(turner.handle, turned, turned_size, 1, &restored, &restored_size, &turn), 0) << tj3GetErrorStr(turner.handle);

    Handle decoder(TJINIT_DECOMPRESS);
    std::vector<unsigned char> upright(pixels.size()), again(pixels.size());
    ASSERT_EQ(tj3DecompressHeader(decoder.handle, turned, turned_size), 0);
    EXPECT_EQ(tj3Get(decoder.handle, TJPARAM_JPEGWIDTH), height);
    EXPECT_EQ(tj3Get(decoder.handle, TJPARAM_JPEGHEIGHT), width);
    ASSERT_EQ(tj3DecompressHeader(decoder.handle, written, size), 0);
    ASSERT_EQ(tj3Decompress8(decoder.handle, written, size, upright.data(), 0, TJPF_RGB), 0);
    ASSERT_EQ(tj3DecompressHeader(decoder.handle, restored, restored_size), 0);
    EXPECT_EQ(tj3Get(decoder.handle, TJPARAM_JPEGWIDTH), width);
    ASSERT_EQ(tj3Decompress8(decoder.handle, restored, restored_size, again.data(), 0, TJPF_RGB), 0);
    EXPECT_EQ(upright, again);
    tj3Free(restored);
    tj3Free(written);
    tj3Free(turned);
}

TEST(Errors, WhatIsNoJpegIsRefusedWithItsReason) {
    const std::array<unsigned char, 8> nothing{1, 2, 3, 4, 5, 6, 7, 8};
    Handle decoder(TJINIT_DECOMPRESS);
    EXPECT_EQ(tj3DecompressHeader(decoder.handle, nothing.data(), nothing.size()), -1);
    EXPECT_EQ(tj3GetErrorCode(decoder.handle), TJERR_FATAL);
    EXPECT_GT(std::string_view(tj3GetErrorStr(decoder.handle)).size(), 0u);
}

// tj3SaveImage and tj3LoadImage read and write PNG with libspng: compat.libspng's, which this program names too.
TEST(PngFiles, ASavedPictureIsLoadedAgainByTheOneLibspngOfTheProgram) {
    EXPECT_STREQ(spng_version_string(), "0.7.4");
    constexpr int width = 40, height = 24;
    const auto pixels = painted(width, height);
    const std::string path = (std::filesystem::temp_directory_path() / "mwrap_libjpeg_turbo_test.png").string();
    Handle tj(TJINIT_COMPRESS);
    ASSERT_EQ(tj3SaveImage8(tj.handle, path.c_str(), pixels.data(), width, 0, height, TJPF_RGB), 0) << tj3GetErrorStr(tj.handle);
    const auto written = bytes_of(path);
    ASSERT_GT(written.size(), 8u);
    EXPECT_EQ(std::string(written.begin() + 1, written.begin() + 4), "PNG");
    int loaded_width = 0, loaded_height = 0, format = TJPF_RGB;
    unsigned char* loaded = tj3LoadImage8(tj.handle, path.c_str(), &loaded_width, 1, &loaded_height, &format);
    ASSERT_NE(loaded, nullptr) << tj3GetErrorStr(tj.handle);
    EXPECT_EQ(loaded_width, width);
    EXPECT_EQ(loaded_height, height);
    EXPECT_EQ(format, TJPF_RGB);
    EXPECT_TRUE(std::ranges::equal(std::span(loaded, pixels.size()), pixels));
    tj3Free(loaded);
    std::filesystem::remove(path);
}

TEST(Constants, TheHeadersMacrosAndTablesByTheirNames) {
    static_assert(jpeg::TJ_NUMPF == 12 && jpeg::TJ_NUMSAMP == 9);
    static_assert(jpeg::TJPAD(13) == 16 && jpeg::TJSCALED(7, tjscalingfactor{1, 2}) == 4);
    static_assert(jpeg::tjPixelSize[TJPF_GRAY] == 1 && jpeg::tjMCUWidth[TJSAMP_420] == 16 && jpeg::tjMCUHeight[TJSAMP_420] == 16);
    static_assert(jpeg::TJUNSCALED.num == 1 && jpeg::TJUNCROPPED.w == 0);
    static_assert(jpeg::TURBOJPEG_VERSION_NUMBER == 3002000);
    int count = 0;
    const tjscalingfactor* factors = tj3GetScalingFactors(&count);
    ASSERT_NE(factors, nullptr);
    EXPECT_EQ(count, 16);
}
