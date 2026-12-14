#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

// Shared skin system for all Ireground plugins.
// The chosen skin is stored in one small file that every plugin reads, so picking a skin
// in any plugin switches all of them (open editors pick it up within about a second).
namespace Skins
{
    struct Skin
    {
        const char* name;
        juce::uint32 bgTop, bgBottom, panel, panelEdge, hover, text, dim, faint, accent, highlight,
                     knobTop, knobBottom, knobFace, knobPointer, knobRing, badge, well, thumb,
                     wallBackTop, wallBackBottom, wallSideNear, wallSideFar, floorFar, floorNear;
        float shadow;      // strength of drop shadows (0..1)
        float ringWidth;   // > 0: knobs get a coloured outer ring (FabFilter style)
    };

    // 0 = Midnight (default, FabFilter Pro-R blue), 1 = Silver (light tape-machine style), 2 = Crimson (FabFilter Saturn red)
    inline const Skin all[] =
    {
        { "Midnight",
          0xff22303f, 0xff111a23, 0xff0e161f, 0xff2a3a4b, 0xff1a2633, 0xffe9eef3, 0xff8394a6, 0xff3b4d60, 0xff5ab4e8, 0xfff2c14e,
          0xff3c4c5e, 0xff17212b, 0xff131c26, 0xffffffff, 0xff5ab4e8, 0xff0d151d, 0xff0a1118, 0xffffffff,
          0xff1c2a39, 0xff15202b, 0xff172330, 0xff1d2b3a, 0xff1f3042, 0xff2a4057,
          0.5f, 0.0f },
        { "Silver",
          0xffeef0f3, 0xffcdd2d8, 0xfff6f7f9, 0xffc2c7ce, 0xffe4e8ee, 0xff2a2e35, 0xff6b727c, 0xffbcc2ca, 0xff5a86d6, 0xff8a74e0,
          0xff3d4046, 0xff0e0f11, 0xff17181b, 0xffffffff, 0xff5a86d6, 0xfffbfcfd, 0xffe6e9ee, 0xffffffff,
          0xffe3e6ea, 0xffd6dade, 0xffd9dde2, 0xffe6e9ed, 0xffcdd2d9, 0xffbec5ce,
          0.22f, 0.0f },
        { "Crimson",
          0xffa11c21, 0xff4a0a0d, 0xff3a0a0d, 0xff7c2c31, 0xff4c1115, 0xfff7ecec, 0xffdba9ab, 0xff803b40, 0xffff6a5e, 0xffb9d3ec,
          0xfff6f8fa, 0xffa3adb8, 0xffe9edf1, 0xff6a1014, 0xffe0262c, 0xff2a0709, 0xff230507, 0xfff6f8fa,
          0xff6a1217, 0xff4c0b0f, 0xff420a0d, 0xff5c1015, 0xff70151a, 0xff8e1e23,
          0.45f, 3.0f },
    };
    constexpr int count = (int) (sizeof (all) / sizeof (all[0]));

    inline juce::File settingsFile()
    {
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                   .getChildFile ("Ireground").getChildFile ("PluginSkin.txt");
    }

    inline int loadIndex()
    {
        const auto name = settingsFile().loadFileAsString().trim();
        for (int i = 0; i < count; ++i)
            if (name.equalsIgnoreCase (all[i].name)) return i;
        return 0;
    }

    inline void saveIndex (int i)
    {
        auto f = settingsFile();
        f.getParentDirectory().createDirectory();
        f.replaceWithText (all[juce::jlimit (0, count - 1, i)].name);
    }

    inline juce::Time fileTime() { return settingsFile().getLastModificationTime(); }
}
