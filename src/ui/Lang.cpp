#include "Lang.h"
#include "LangData.h"   // built-in zh-CN pack (lang/zh-CN.txt, embedded by CMake)

namespace hydra::lang
{
namespace
{
juce::String& current()
{
    static juce::String code = "zh-CN";
    return code;
}

juce::File storedFile() { return appDataDir().getChildFile ("language.txt"); }

/** The pack file for a code: next to the exe first (a release ships its lang folder there),
    then in the user data folder (where a custom pack survives updates). */
juce::File packFile (const juce::String& code)
{
    for (auto folder : langFolders())
    {
        auto f = folder.getChildFile (code + ".txt");
        if (f.existsAsFile()) return f;
    }
    return {};
}
} // namespace

juce::Array<juce::File> langFolders()
{
    juce::Array<juce::File> folders;
    folders.add (juce::File::getSpecialLocation (juce::File::currentExecutableFile)
                     .getParentDirectory().getChildFile ("lang"));
    folders.add (appDataDir().getChildFile ("lang"));
    return folders;
}

juce::String currentCode() { return current(); }

void apply (const juce::String& code)
{
    current() = code.isNotEmpty() ? code : "zh-CN";
    if (current() == "en")
    {
        juce::LocalisedStrings::setCurrentMappings (nullptr);
        return;
    }
    juce::String contents;
    if (auto f = packFile (current()); f.existsAsFile())
        contents = f.loadFileAsString();
    else if (current() == "zh-CN")
        contents = juce::String::fromUTF8 (LangData::zh_CN_txt, LangData::zh_CN_txtSize);
    if (contents.isEmpty())
    {
        juce::LocalisedStrings::setCurrentMappings (nullptr);   // unknown pack: English original
        return;
    }
    juce::LocalisedStrings::setCurrentMappings (new juce::LocalisedStrings (contents, false));
}

juce::String storedCode()
{
    auto code = storedFile().loadFileAsString().trim();
    return code.isNotEmpty() ? code : "zh-CN";
}

void storeCode (const juce::String& code)
{
    storedFile().replaceWithText (code + "\n");
}

juce::StringArray availableCodes()
{
    juce::StringArray codes { "en", "zh-CN" };
    for (auto folder : langFolders())
        for (auto f : folder.findChildFiles (juce::File::findFiles, false, "*.txt"))
        {
            auto code = f.getFileNameWithoutExtension();
            if (code.isNotEmpty() && ! codes.contains (code)) codes.add (code);
        }
    return codes;
}

juce::String displayName (const juce::String& code)
{
    if (code == "en")    return TRANS ("English");
    if (code == "zh-CN") return juce::String::fromUTF8 ("简体中文");
    return code;
}
} // namespace hydra::lang
