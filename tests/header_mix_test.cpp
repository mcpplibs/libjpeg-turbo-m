// The raw header and the import in one translation unit (the header first, the
// canonical order): the module's names are the very same entities, and every
// adapted constant has the value the header's macro or table has.
#include <turbojpeg.h>
#include <gtest/gtest.h>

import std;
import mcpplibs.mwrap.libjpeg_turbo;

TEST(HeaderMix, SameEntities) {
    static_assert(std::is_same_v<decltype(&::tj3Destroy), void (*)(tjhandle)>);
    static_assert(std::is_same_v<tjhandle, void*>);
    tjhandle handle = tj3Init(TJINIT_DECOMPRESS);  // the header's macro
    ASSERT_NE(handle, nullptr);
    EXPECT_EQ(tj3Get(handle, TJPARAM_QUALITY), -1);
    tj3Destroy(handle);
}

// The header's macros are in force here, so the adapted names are reached through an alias and
// compared with what the macros give; the tables, which are objects in both, element by element.
TEST(HeaderMix, AdaptedValuesAreTheHeaders) {
    namespace jpeg = mcpplibs::mwrap::libjpeg_turbo;
    for (int format = 0; format < TJ_NUMPF; ++format) {
        EXPECT_EQ(jpeg::tjPixelSize[format], ::tjPixelSize[format]);
        EXPECT_EQ(jpeg::tjRedOffset[format], ::tjRedOffset[format]);
        EXPECT_EQ(jpeg::tjGreenOffset[format], ::tjGreenOffset[format]);
        EXPECT_EQ(jpeg::tjBlueOffset[format], ::tjBlueOffset[format]);
        EXPECT_EQ(jpeg::tjAlphaOffset[format], ::tjAlphaOffset[format]);
    }
    for (int sampling = 0; sampling < TJ_NUMSAMP; ++sampling) {
        EXPECT_EQ(jpeg::tjMCUWidth[sampling], ::tjMCUWidth[sampling]);
        EXPECT_EQ(jpeg::tjMCUHeight[sampling], ::tjMCUHeight[sampling]);
    }
    EXPECT_EQ(jpeg::TJUNSCALED.num, ::TJUNSCALED.num);
    EXPECT_EQ(jpeg::TJUNSCALED.denom, ::TJUNSCALED.denom);
    EXPECT_EQ(jpeg::TJUNCROPPED.w, ::TJUNCROPPED.w);
}
