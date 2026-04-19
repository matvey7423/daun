#include "menu.hpp"
#include "cfg.hpp"
#include "cfg_manager.hpp"
#include "theme/theme.hpp"
#include "Android_draw/draw.h"
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "menu/minecraft_font.h"

#include <GLES3/gl3.h>
#include <cmath>
#include <cstdint>
#include <vector>

#include "../../../../../assets/ragelogo.h"
#include "../../../../../assets/visuallogo.h"
#include "../../../../../assets/misclogo.h"
#include "../../../../../assets/skins.h"
#include "../../../../../assets/configlogo.h"

extern ImFont* espFont;
extern ImFont* fontMedium;

ImFont* pixelFont = nullptr;
ImTextureID g_sidebarTabIcons[5] = { 0, 0, 0, 0, 0 };
float g_sidebarTabIconAspect[5] = { 1.f, 1.f, 1.f, 1.f, 1.f };

static GLuint g_sidebarTextures[5] = { 0, 0, 0, 0, 0 };

static void ReleaseSidebarTextures()
{
    for (int i = 0; i < 5; ++i)
    {
        if (g_sidebarTextures[i] != 0)
        {
            glDeleteTextures(1, &g_sidebarTextures[i]);
            g_sidebarTextures[i] = 0;
        }
        g_sidebarTabIcons[i] = 0;
        g_sidebarTabIconAspect[i] = 1.f;
    }
}

static bool CreateTextureFromRgb(const unsigned char* rgb, int width, int height, GLuint* outTexture)
{
    if (!rgb || width <= 0 || height <= 0 || !outTexture)
        return false;

    int texWidth = width;
    int texHeight = height;
    const int maxIconDim = 128;
    if (width > maxIconDim || height > maxIconDim)
    {
        if (width >= height)
        {
            texWidth = maxIconDim;
            texHeight = (height * maxIconDim) / width;
        }
        else
        {
            texHeight = maxIconDim;
            texWidth = (width * maxIconDim) / height;
        }
        if (texWidth < 1) texWidth = 1;
        if (texHeight < 1) texHeight = 1;
    }

    std::vector<std::uint8_t> rgba(static_cast<size_t>(texWidth * texHeight * 4), 0);

    for (int y = 0; y < texHeight; ++y)
    {
        for (int x = 0; x < texWidth; ++x)
        {
            const float srcX = ((x + 0.5f) * static_cast<float>(width) / static_cast<float>(texWidth)) - 0.5f;
            const float srcY = ((y + 0.5f) * static_cast<float>(height) / static_cast<float>(texHeight)) - 0.5f;

            int x0 = static_cast<int>(floorf(srcX));
            int y0 = static_cast<int>(floorf(srcY));
            float fx = srcX - static_cast<float>(x0);
            float fy = srcY - static_cast<float>(y0);

            if (x0 < 0) { x0 = 0; fx = 0.0f; }
            if (y0 < 0) { y0 = 0; fy = 0.0f; }

            int x1 = x0 + 1;
            int y1 = y0 + 1;
            if (x1 >= width) { x1 = width - 1; fx = 0.0f; }
            if (y1 >= height) { y1 = height - 1; fy = 0.0f; }

            const unsigned char* p00 = rgb + ((y0 * width + x0) * 3);
            const unsigned char* p10 = rgb + ((y0 * width + x1) * 3);
            const unsigned char* p01 = rgb + ((y1 * width + x0) * 3);
            const unsigned char* p11 = rgb + ((y1 * width + x1) * 3);

            const float w00 = (1.0f - fx) * (1.0f - fy);
            const float w10 = fx * (1.0f - fy);
            const float w01 = (1.0f - fx) * fy;
            const float w11 = fx * fy;

            const float r = p00[0] * w00 + p10[0] * w10 + p01[0] * w01 + p11[0] * w11;
            const float g = p00[1] * w00 + p10[1] * w10 + p01[1] * w01 + p11[1] * w11;
            const float b = p00[2] * w00 + p10[2] * w10 + p01[2] * w01 + p11[2] * w11;
            const std::uint8_t a = static_cast<std::uint8_t>((r > g ? (r > b ? r : b) : (g > b ? g : b)));

            const size_t di = static_cast<size_t>((y * texWidth + x) * 4);
            rgba[di + 0] = 255;
            rgba[di + 1] = 255;
            rgba[di + 2] = 255;
            rgba[di + 3] = a;
        }
    }

    GLuint tex = 0;
    glGenTextures(1, &tex);
    if (tex == 0)
        return false;

    glBindTexture(GL_TEXTURE_2D, tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texWidth, texHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());

    *outTexture = tex;
    return true;
}

static void BuildSidebarTextures()
{
    ReleaseSidebarTextures();

    struct IconSource
    {
        const unsigned char* data;
        int width;
        int height;
    };

    const IconSource sources[5] = {
        { rage_logo_data, rage_logo_width, rage_logo_height },
        { visual_logo_data, visual_logo_width, visual_logo_height },
        { misc_logo_data, misc_logo_width, misc_logo_height },
        { skins_logo_data, skins_logo_width, skins_logo_height },
        { config_logo_data, config_logo_width, config_logo_height },
    };

    for (int i = 0; i < 5; ++i)
    {
        if (CreateTextureFromRgb(sources[i].data, sources[i].width, sources[i].height, &g_sidebarTextures[i]))
        {
            g_sidebarTabIcons[i] = reinterpret_cast<ImTextureID>(static_cast<intptr_t>(g_sidebarTextures[i]));
            g_sidebarTabIconAspect[i] = static_cast<float>(sources[i].width) / static_cast<float>(sources[i].height);
        }
    }
}

// Shared menu source: this is the exact desktop preview menu.
// Edit /menu.cpp in project root, and Android will use the same UI code.
#include "../../../../../menu.cpp"

namespace ui::menu {

bool g_showMenu = true;
static bool g_firstFrame = true;

void updateESPFont()
{
    ImGuiIO& io = ImGui::GetIO();

    ImFontConfig fontCfg{};
    fontCfg.OversampleH = 4;
    fontCfg.OversampleV = 4;
    fontCfg.PixelSnapH = false;

    espFont = io.Fonts->AddFontFromMemoryTTF(
        (void*)minecraft_font_data,
        minecraft_font_size,
        cfg::visuals::esp_font_size,
        &fontCfg,
        io.Fonts->GetGlyphRangesCyrillic());

    if (!espFont)
        espFont = io.Fonts->AddFontDefault();

    ImGui_ImplOpenGL3_DestroyFontsTexture();
    ImGui_ImplOpenGL3_CreateFontsTexture();
}

ImFont* getCurrentESPFont()
{
    return espFont;
}

static void DrawWatermarkToggleButton()
{
    ImGuiIO& io = ImGui::GetIO();
    float uiScale = 1.0f;
#ifdef __ANDROID__
    if (io.DisplaySize.y > 0.0f)
    {
        uiScale = io.DisplaySize.y / 1080.0f;
        if (uiScale < 0.90f) uiScale = 0.90f;
        if (uiScale > 1.25f) uiScale = 1.25f;
    }
#endif

    const ImVec2 pos(10.0f * uiScale, 10.0f * uiScale);
    const ImVec2 size(140.0f * uiScale, 28.0f * uiScale);

    ImGui::SetNextWindowPos(pos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(size, ImGuiCond_Always);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin(
        "##watermark_toggle_btn",
        nullptr,
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize);

    if (ImGui::InvisibleButton("##watermark_toggle_click", size))
        g_showMenu = !g_showMenu;

    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 min = ImGui::GetItemRectMin();
    const ImVec2 max = ImGui::GetItemRectMax();
    dl->AddRectFilled(min, max, IM_COL32(10, 10, 10, 190), 3.0f * uiScale);
    dl->AddRect(min, max, IM_COL32(65, 65, 65, 220), 3.0f * uiScale);

    const char* txt = g_showMenu ? "watermark  [on]" : "watermark [off]";
    const ImVec2 textSize = ImGui::CalcTextSize(txt);
    dl->AddText(
        ImVec2(min.x + (size.x - textSize.x) * 0.5f, min.y + (size.y - textSize.y) * 0.5f),
        IM_COL32(230, 230, 230, 255),
        txt);

    ImGui::End();
    ImGui::PopStyleVar();
}

void render()
{
    if (g_firstFrame)
    {
        ImGuiIO& io = ImGui::GetIO();

        ImFontConfig menuFontCfg{};
        menuFontCfg.OversampleH = 3;
        menuFontCfg.OversampleV = 3;
        menuFontCfg.PixelSnapH = false;

        float menuFontSize = 15.0f;
#ifdef __ANDROID__
        const float h = io.DisplaySize.y;
        if (h > 0.0f)
        {
            menuFontSize = 15.0f * (h / 700.0f);
#if defined(__x86_64__) || defined(__i386__)
            menuFontSize *= 0.78f;
            if (menuFontSize < 18.0f) menuFontSize = 18.0f;
            if (menuFontSize > 28.0f) menuFontSize = 28.0f;
#else
            if (menuFontSize < 22.0f) menuFontSize = 22.0f;
            if (menuFontSize > 34.0f) menuFontSize = 34.0f;
#endif
        }
#endif

        pixelFont = io.Fonts->AddFontFromMemoryTTF(
            (void*)minecraft_font_data,
            minecraft_font_size,
            menuFontSize,
            &menuFontCfg,
            io.Fonts->GetGlyphRangesCyrillic());

        if (!pixelFont)
            pixelFont = fontMedium;

        BuildSidebarTextures();
        updateESPFont();
        g_firstFrame = false;
    }

    DrawWatermarkToggleButton();

    if (!g_showMenu)
        return;

    ::RenderSkeetMenu();
}

} // namespace ui::menu
