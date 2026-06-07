#include "StyleRepository.h"

#include <stdexcept>
#include <filesystem>

#include <ImFileDialog.h>
#include <GLFW/glfw3.h> // Will drag system OpenGL headers

#include <imgui.h>
#include <imgui_freetype.h>
#include <implot.h>

#include "Base/Resources.h"

#include "Fonts/DroidSans.h"
#include "Fonts/DroidSansBold.h"
#include "Fonts/Cousine-Regular.h"
#include "Fonts/AlienIconFont.h"
#include "Fonts/FontAwesomeSolid.h"
#include "Fonts/IconsFontAwesome5.h"
#include "Fonts/Reef.h"

#include "ChineseGlyphs.h"

#include "WindowController.h"

namespace
{
    // Path to the Chinese font shipped in the resources folder. We use Noto Sans SC (Source Han
    // Sans, SIL OFL license — freely redistributable, unlike the proprietary MS YaHei), merged on
    // top of the Latin base fonts so that the translated UI can be rendered.
    std::filesystem::path const ChineseFontPath = Const::ResourcePath / "NotoSansSC.ttf";

    // Returns the glyph range covering exactly the Chinese characters used by the translation.
    // ImGui's built-in "simplified common" range is missing ~25 characters we actually use (模/拟/
    // 浏/渲/辐/辑/钮/阈 ...), so instead we bake precisely the glyphs listed in ChineseGlyphs.h via
    // an ImFontGlyphRangesBuilder. This guarantees no missing-glyph boxes while keeping the font
    // atlas minimal. The returned vector is static so the pointer stays valid until atlas build.
    ImWchar const* getChineseGlyphRanges()
    {
        static ImVector<ImWchar> ranges;
        if (ranges.empty()) {
            ImFontGlyphRangesBuilder builder;
            builder.AddRanges(ImGui::GetIO().Fonts->GetGlyphRangesDefault());  // basic Latin + symbols
            builder.AddText(ChineseUsedGlyphsUtf8);                            // all CJK chars we use
            builder.BuildRanges(&ranges);
        }
        return ranges.Data;
    }

    // Merges Noto Sans SC into the font that was added last, supplying CJK glyphs at the given
    // size. The Latin base font keeps priority for ASCII, so digits/icons stay crisp while Chinese
    // text falls back to Noto Sans SC. Does nothing (logs nothing fatal) if the font file is missing,
    // in which case Chinese characters render as the missing-glyph box but the program still runs.
    void mergeChineseFont(ImGuiIO& io, float fontSize)
    {
        if (!std::filesystem::exists(ChineseFontPath)) {
            return;
        }
        ImFontConfig configChinese;
        configChinese.MergeMode = true;
        // Open-source release uses Noto Sans SC (SIL OFL, freely redistributable). Its Regular weight
        // looks too thin next to the Latin fonts, so artificially embolden it for a heavier look.
        configChinese.FontBuilderFlags = ImGuiFreeTypeBuilderFlags_LightHinting | ImGuiFreeTypeBuilderFlags_Bold;
        configChinese.GlyphOffset = ImVec2(0.0f, 0.0f);
        io.Fonts->AddFontFromFileTTF(
            ChineseFontPath.string().c_str(), fontSize, &configChinese, getChineseGlyphRanges());
    }
}

void StyleRepository::setup()
{
    auto scaleFactor = WindowController::get().getContentScaleFactor();

    auto& style = ImGui::GetStyle();
    style.ScaleAllSizes(scaleFactor);


    ImFontConfig configMerge;
    configMerge.MergeMode = true;
    configMerge.FontBuilderFlags = ImGuiFreeTypeBuilderFlags_LightHinting;

    ImGuiIO& io = ImGui::GetIO();

    //default font (small with icons)
    io.Fonts->AddFontFromMemoryCompressedTTF(DroidSans_compressed_data, DroidSans_compressed_size, 16.0f * scaleFactor);
    {
        static const ImWchar rangesIcons[] = {ICON_MIN_FA, ICON_MAX_FA, 0};
        io.Fonts->AddFontFromMemoryCompressedTTF(
            FontAwesomeSolid_compressed_data, FontAwesomeSolid_compressed_size, 16.0f * scaleFactor, &configMerge, rangesIcons);
    }
    mergeChineseFont(io, 16.0f * scaleFactor);

    //small bold font
    _smallBoldFont = io.Fonts->AddFontFromMemoryCompressedTTF(DroidSansBold_compressed_data, DroidSansBold_compressed_size, 16.0f * scaleFactor);
    mergeChineseFont(io, 16.0f * scaleFactor);

    //medium bold font
    _mediumBoldFont = io.Fonts->AddFontFromMemoryCompressedTTF(DroidSansBold_compressed_data, DroidSansBold_compressed_size, 24.0f * scaleFactor);
    mergeChineseFont(io, 24.0f * scaleFactor);

    //medium font
    _mediumFont = io.Fonts->AddFontFromMemoryCompressedTTF(DroidSans_compressed_data, DroidSans_compressed_size, 24.0f * scaleFactor);
    mergeChineseFont(io, 24.0f * scaleFactor);

    //large font
    _largeFont = io.Fonts->AddFontFromMemoryCompressedTTF(DroidSans_compressed_data, DroidSans_compressed_size, 48.0f * scaleFactor);
    // Note: no Chinese merge here. This 48px font only renders numbers (selection counts, cell
    // execution numbers), never Chinese text, so baking CJK glyphs at this size would waste atlas.

    //icon font
    _iconFont = io.Fonts->AddFontFromMemoryCompressedTTF(AlienIconFont_compressed_data, AlienIconFont_compressed_size, 24.0f * scaleFactor);
    {
        static const ImWchar rangesIcons[] = {ICON_MIN_FA, ICON_MAX_FA, 0};
        io.Fonts->AddFontFromMemoryCompressedTTF(
            FontAwesomeSolid_compressed_data, FontAwesomeSolid_compressed_size, 28.0f * scaleFactor, &configMerge, rangesIcons);
    }

    //monospace medium font
    _monospaceMediumFont = io.Fonts->AddFontFromMemoryCompressedTTF(Cousine_Regular_compressed_data, Cousine_Regular_compressed_size, 14.0f * scaleFactor);
    mergeChineseFont(io, 14.0f * scaleFactor);

    //monospace large font
    _monospaceLargeFont = io.Fonts->AddFontFromMemoryCompressedTTF(Cousine_Regular_compressed_data, Cousine_Regular_compressed_size, 128.0f * scaleFactor);
    mergeChineseFont(io, 128.0f * scaleFactor);  // OverlayController renders Chinese messages ("运行", "已复制..." etc.) with this font

    _reefMediumFont = io.Fonts->AddFontFromMemoryCompressedTTF(Reef_compressed_data, Reef_compressed_size, 24.0f * scaleFactor);
    mergeChineseFont(io, 24.0f * scaleFactor);
    _reefLargeFont = io.Fonts->AddFontFromMemoryCompressedTTF(Reef_compressed_data, Reef_compressed_size, 64.0f * scaleFactor);
    mergeChineseFont(io, 64.0f * scaleFactor);  // splash-screen title "人工生命环境" is rendered with this font

    io.Fonts->Build();
}

ImFont* StyleRepository::getIconFont() const
{
    return _iconFont;
}

ImFont* StyleRepository::getSmallBoldFont() const
{
    return _smallBoldFont;
}

ImFont* StyleRepository::getMediumBoldFont() const
{
    return _mediumBoldFont;
}

ImFont* StyleRepository::getMediumFont() const
{
    return _mediumFont;
}

ImFont* StyleRepository::getLargeFont() const
{
    return _largeFont;
}

ImFont* StyleRepository::getMonospaceMediumFont() const
{
    return _monospaceMediumFont;
}

ImFont* StyleRepository::getMonospaceLargeFont() const
{
    return _monospaceLargeFont;
}

ImFont* StyleRepository::getReefMediumFont() const
{
    return _reefMediumFont;
}

ImFont* StyleRepository::getReefLargeFont() const
{
    return _reefLargeFont;
}

float StyleRepository::scale(float value) const
{
    return WindowController::get().getContentScaleFactor() * value;
}

float StyleRepository::scaleInverse(float value) const
{
    return value / WindowController::get().getContentScaleFactor();
}
