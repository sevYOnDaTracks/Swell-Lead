#pragma once
// Langue de l'interface des plugins Swell Audio.
// Anglais par défaut. Le français ou l'espagnol se choisit dans l'app Swell Audio (Réglages),
// qui écrit le fichier partagé plugin-settings.json : { "pluginLanguage": "en" | "fr" | "es" }.
//   macOS   : ~/Library/Application Support/Swell Audio/plugin-settings.json
//   Windows : %APPDATA%\Swell Audio\plugin-settings.json
// La langue est lue une fois par processus : un changement s'applique au prochain lancement du DAW.
//
// Usage : swell::tr ("Output", "Sortie", "Salida")
// Les trois textes sont en UTF-8 (le CMake ajoute /utf-8 pour MSVC).

#include <array>
#include <initializer_list>
#include <juce_core/juce_core.h>

namespace swell
{
enum class Lang { en, fr, es };

inline juce::File pluginSettingsFile()
{
    auto base = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory);
   #if JUCE_MAC
    return base.getChildFile ("Application Support/Swell Audio/plugin-settings.json");
   #else
    return base.getChildFile ("Swell Audio/plugin-settings.json");
   #endif
}

inline Lang readLanguage()
{
    const auto file = pluginSettingsFile();
    if (! file.existsAsFile())
        return Lang::en;
    const auto json = juce::JSON::parse (file.loadFileAsString());
    const auto code = json.getProperty ("pluginLanguage", "en").toString().trim().toLowerCase();
    if (code == "fr") return Lang::fr;
    if (code == "es") return Lang::es;
    return Lang::en;
}

inline Lang language()
{
    static const Lang lang = readLanguage();
    return lang;
}

inline juce::String tr (const char* en, const char* fr, const char* es)
{
    switch (language())
    {
        case Lang::fr: return juce::String::fromUTF8 (fr);
        case Lang::es: return juce::String::fromUTF8 (es);
        case Lang::en: break;
    }
    return juce::String::fromUTF8 (en);
}

inline juce::StringArray tr (std::initializer_list<std::array<const char*, 3>> items)
{
    juce::StringArray out;
    for (const auto& i : items)
        out.add (tr (i[0], i[1], i[2]));
    return out;
}
} // namespace swell
