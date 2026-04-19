#pragma once

#include "imgui.h"
#include "imgui_internal.h"
#include <map>
#include <string>
#include <vector>

static std::vector<unsigned int> keys_pressed;
static int refocus = 0;

namespace ImGui {

static std::map<const char *, int> g_KeypadApplyMap;
static char *g_KeypadCurrentLabel = nullptr;
static std::string *g_KeypadEditStrPtr = nullptr;
static std::string g_KeypadEditStrRestore;

static int InputKeypad(ImFont *font, const char *label, bool *p_visible, std::string *value) {
    int ret = 0;
    if (p_visible && !*p_visible) return ret;
    if (!value || !label) return ret;

    ImVec2 csize = GetContentRegionAvail();
    int n = (csize.y / 5);
    ImGuiStyle &style = GetStyle();

    if (BeginChild(label, ImVec2(0, 0), true)) {
        csize = GetContentRegionAvail();
        n = (csize.y / 5) - style.ItemSpacing.y;
        ImVec2 bsize(n, n);

        PushStyleVar(ImGuiStyleVar_FrameRounding, 6);

        static std::string k = "";
        static bool bigText = false;
        static bool other = false;

        PushFont(font);

        if (Button("ESC", {50, (float)n})) k = "ESC";
        SameLine();
        if (Button("1", bsize)) k = "1";
        SameLine();
        if (Button("2", bsize)) k = "2";
        SameLine();
        if (Button("3", bsize)) k = "3";
        SameLine();
        if (Button("4", bsize)) k = "4";
        SameLine();
        if (Button("5", bsize)) k = "5";
        SameLine();
        if (Button("6", bsize)) k = "6";
        SameLine();
        if (Button("7", bsize)) k = "7";
        SameLine();
        if (Button("8", bsize)) k = "8";
        SameLine();
        if (Button("9", bsize)) k = "9";
        SameLine();
        if (Button("0", bsize)) k = "0";

        SetCursorPosX(35);

        if (Button(bigText ? "Q" : other ? "@" : "q", bsize)) k = bigText ? "Q" : other ? "@" : "q";
        SameLine();
        if (Button(bigText ? "W" : other ? "#" : "w", bsize)) k = bigText ? "W" : other ? "#" : "w";
        SameLine();
        if (Button(bigText ? "E" : other ? "$" : "e", bsize)) k = bigText ? "E" : other ? "$" : "e";
        SameLine();
        if (Button(bigText ? "R" : other ? "_" : "r", bsize)) k = bigText ? "R" : other ? "_" : "r";
        SameLine();
        if (Button(bigText ? "T" : other ? "&" : "t", bsize)) k = bigText ? "T" : other ? "&" : "t";
        SameLine();
        if (Button(bigText ? "Y" : other ? "-" : "y", bsize)) k = bigText ? "Y" : other ? "-" : "y";
        SameLine();
        if (Button(bigText ? "U" : other ? "+" : "u", bsize)) k = bigText ? "U" : other ? "+" : "u";
        SameLine();
        if (Button(bigText ? "I" : other ? "(" : "i", bsize)) k = bigText ? "I" : other ? "(" : "i";
        SameLine();
        if (Button(bigText ? "O" : other ? ")" : "o", bsize)) k = bigText ? "O" : other ? ")" : "o";
        SameLine();
        if (Button(bigText ? "P" : other ? "/" : "p", bsize)) k = bigText ? "P" : other ? "/" : "p";

        SetCursorPosX(35);

        if (Button(bigText ? "A" : other ? "*" : "a", bsize)) k = bigText ? "A" : other ? "*" : "a";
        SameLine();
        if (Button(bigText ? "S" : other ? "\"" : "s", bsize)) k = bigText ? "S" : other ? "\"" : "s";
        SameLine();
        if (Button(bigText ? "D" : other ? "'" : "d", bsize)) k = bigText ? "D" : other ? "'" : "d";
        SameLine();
        if (Button(bigText ? "F" : other ? ":" : "f", bsize)) k = bigText ? "F" : other ? ":" : "f";
        SameLine();
        if (Button(bigText ? "G" : other ? ";" : "g", bsize)) k = bigText ? "G" : other ? ";" : "g";
        SameLine();
        if (Button(bigText ? "H" : other ? "!" : "h", bsize)) k = bigText ? "H" : other ? "!" : "h";
        SameLine();
        if (Button(bigText ? "J" : other ? "?" : "j", bsize)) k = bigText ? "J" : other ? "?" : "j";
        SameLine();
        if (Button(bigText ? "K" : other ? "~" : "k", bsize)) k = bigText ? "K" : other ? "~" : "k";
        SameLine();
        if (Button(bigText ? "L" : other ? "`" : "l", bsize)) k = bigText ? "L" : other ? "`" : "l";
        SameLine();
        if (Button("DEL", bsize)) k = "DEL";

        if (Button("UP", {50, (float)n})) k = "UP";
        SameLine();
        if (Button(bigText ? "Z" : other ? "|" : "z", bsize)) k = bigText ? "Z" : other ? "|" : "z";
        SameLine();
        if (Button(bigText ? "X" : other ? "{" : "x", bsize)) k = bigText ? "X" : other ? "{" : "x";
        SameLine();
        if (Button(bigText ? "C" : other ? "}" : "c", bsize)) k = bigText ? "C" : other ? "}" : "c";
        SameLine();
        if (Button(bigText ? "V" : other ? "%" : "v", bsize)) k = bigText ? "V" : other ? "%" : "v";
        SameLine();
        if (Button(bigText ? "B" : other ? "^" : "b", bsize)) k = bigText ? "B" : other ? "^" : "b";
        SameLine();
        if (Button(bigText ? "N" : other ? "[" : "n", bsize)) k = bigText ? "N" : other ? "[" : "n";
        SameLine();
        if (Button(bigText ? "M" : other ? "]" : "m", bsize)) k = bigText ? "M" : other ? "]" : "m";
        SameLine();
        if (Button("Enter", {100, (float)n})) k = "ENTER";

        SetCursorPosX(85);

        if (Button("?#@", {50, (float)n})) k = "OTHER";
        SameLine();
        if (Button(",", bsize)) k = ",";
        SameLine();
        if (Button("Space", {100, (float)n})) k = " ";
        SameLine();
        if (Button(".", bsize)) k = ".";
        SameLine();
        if (Button("Clear", {100, (float)n})) k = "CLEAR";

        PopFont();
        PopStyleVar();

        if (!k.empty()) {
            if (k != "ENTER" && k != "ESC" && k != "DEL" && k != "CLEAR" && k != "OTHER" && k != "UP") {
                value->append(k);
            } else {
                if (k == "ENTER") {
                    ret = 1;
                } else if (k == "DEL") {
                    if (!value->empty()) {
                        value->pop_back();
                    }
                } else if (k == "CLEAR") {
                    value->clear();
                } else if (k == "ESC") {
                    ret = -1;
                }

                if (k == "UP") {
                    bigText = true;
                } else {
                    bigText = false;
                }

                if (k == "OTHER") {
                    other = true;
                } else {
                    other = false;
                }
            }
            if (ret) *p_visible = false;
        }
        k.clear();
        EndChild();
    }

    g_KeypadApplyMap[label] = ret;
    return ret;
}

static int KeypadEditString(const char *label, std::string *value) {
    if (!label || !value) return 0;

    bool is_empty = value->empty();
    std::string display_text = is_empty ? label : *value;
    
    if (is_empty) {
        PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    }
    
    PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.0f, 0.5f));
    if (Button(display_text.c_str(), ImVec2(GetContentRegionAvail().x, 0))) {
        if (value != g_KeypadEditStrPtr) {
            g_KeypadEditStrRestore = *value;
            g_KeypadEditStrPtr = value;
            g_KeypadApplyMap[label] = 0;
            g_KeypadCurrentLabel = (char *)label;
        }
        OpenPopup("keyboard");
    }
    PopStyleVar();
    
    if (is_empty) {
        PopStyleColor();
    }

    if (g_KeypadApplyMap[label] == 1) {
        g_KeypadApplyMap[label] = 0;
        return 1;
    } else if (g_KeypadApplyMap[label] == -1) {
        g_KeypadApplyMap[label] = 0;
        return -1;
    }
    return 0;
}

static void PopupKeypad(ImFont *font) {
    ImVec2 center = GetMainViewport()->GetCenter();
    SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    SetNextWindowSize(ImVec2(700, 370));

    bool open = true;
    if (BeginPopupModal("keyboard", &open, ImGuiWindowFlags_NoResize)) {
        if (g_KeypadEditStrPtr != nullptr) {
            bool gShowKeypad = true;
            int r = InputKeypad(font, "Keypad Input", &gShowKeypad, g_KeypadEditStrPtr);

            if (r == -1) {
                *g_KeypadEditStrPtr = g_KeypadEditStrRestore;
                g_KeypadApplyMap[g_KeypadCurrentLabel] = -1;
            } else if (r == 1) {
                g_KeypadApplyMap[g_KeypadCurrentLabel] = 1;
            }

            if (!gShowKeypad) CloseCurrentPopup();
        }
        EndPopup();
    }
    
    if (!open && g_KeypadEditStrPtr) {
        *g_KeypadEditStrPtr = g_KeypadEditStrRestore;
        g_KeypadApplyMap[g_KeypadCurrentLabel] = -1;
    }
}

} // namespace ImGui