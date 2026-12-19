#pragma once

#include "../Common.h"

namespace hydra::lang
{
/** UI language (localisation). Every user-facing string in src/ui is wrapped in TRANS(); JUCE's
    LocalisedStrings maps the English original to the chosen language, and anything without a
    translation stays English.

    Language packs are plain text files "<code>.txt" in JUCE's LocalisedStrings format
    ("English" = "translation"), looked up first in a "lang" folder next to the exe, then in
    %APPDATA%/HydraMixer/lang. Simplified Chinese (zh-CN) is built into the exe as the default
    of this fork and can be overridden by a lang/zh-CN.txt file. "en" is the untranslated
    original. Custom packs: copy lang/en.txt, rename it (e.g. ja.txt), translate the right-hand
    side, drop it into a lang folder and pick it in Settings > Display > Language.
    Switching takes effect after a restart (strings are translated when a window is built). */

/** The language code in use ("zh-CN" unless the user picked another one). */
juce::String currentCode();

/** Loads the mappings for a language code and makes them current. Unknown codes and missing
    files fall back to English. Safe to call before any window exists. */
void apply (const juce::String& code);

/** Code stored in %APPDATA%/HydraMixer/language.txt (read at startup, before the session is
    loaded, so even the installer window is translated). "zh-CN" when nothing is stored. */
juce::String storedCode();
void storeCode (const juce::String& code);

/** All selectable languages: "en", "zh-CN" and every pack found in the lang folders. */
juce::StringArray availableCodes();

/** What the settings list shows for a code ("English", "简体中文", else the code itself). */
juce::String displayName (const juce::String& code);

/** The lang folders that are searched, exe folder first. */
juce::Array<juce::File> langFolders();
} // namespace hydra::lang
