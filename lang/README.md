# Language packs / 语言包

Hydra Mixer (this fork) starts in Simplified Chinese. Switch the language in
**Settings > Display > Language**; the change takes effect after a restart.

本分支默认简体中文。在 **设置 > 显示 > 语言** 里切换语言，重启后生效。

## Built-in packs

| File | Language |
|---|---|
| `en.txt` | English (the original strings, also the template for custom packs) |
| `zh-CN.txt` | 简体中文 (also embedded in the exe, so it works without this folder) |

## Make your own pack / 自定义语言包

1. Copy `en.txt` and rename it to your language code, e.g. `ja.txt`, `de.txt`, `zh-TW.txt`.
2. Translate the right-hand side of each line. Keep the left-hand side (the English
   original) exactly as it is — it is the lookup key. Keep leading/trailing spaces and
   `\n` line breaks; they are part of the text layout.
3. Put the file into a `lang` folder next to `Hydra Mixer.exe`, or into
   `%APPDATA%\HydraMixer\lang` (that one survives updates).
4. Restart Hydra Mixer and pick your language in Settings > Display > Language.
   Strings without a translation stay in English, so a partial pack is fine.

Format (JUCE LocalisedStrings), one string per line:

```
"Settings" = "设置"
"Restart Hydra Mixer to apply the new language." = "重启 Hydra Mixer 后新语言生效。"
```

Editing `zh-CN.txt` next to the exe overrides the built-in Chinese pack the same way.

## 制作自己的语言包

1. 复制 `en.txt`，改名为语言代码，如 `ja.txt`、`zh-TW.txt`。
2. 翻译每行等号右边的文本；左边英文原文是查找键，不要改动。保留前导/尾随空格和 `\n` 换行。
3. 把文件放进 exe 同目录的 `lang` 文件夹，或 `%APPDATA%\HydraMixer\lang`（更新后保留）。
4. 重启 Hydra Mixer，在 设置 > 显示 > 语言 里选择。没翻译的字符串会显示英文，可以只译一部分。
