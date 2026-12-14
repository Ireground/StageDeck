#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

#include "Skins.h"

// Current colours. Changed in place when the skin changes (see Pal::apply).
namespace Pal
{
    inline juce::Colour bgTop, bgBottom, panel, panelEdge, hover, text, dim, faint, blue, gold,
        knobTop, knobBottom, knobFace, knobPointer, knobRing, badge, well, thumb,
        wallBackTop, wallBackBottom, wallSideNear, wallSideFar, floorFar, floorNear;
    inline float shadow = 0.5f, ringWidth = 0.0f;
    inline int skinIndex = -1;

    inline void apply (int index)
    {
        const auto& k = Skins::all[juce::jlimit (0, Skins::count - 1, index)];
        auto c = [] (juce::uint32 v) { return juce::Colour (v); };
        bgTop = c (k.bgTop); bgBottom = c (k.bgBottom); panel = c (k.panel); panelEdge = c (k.panelEdge); hover = c (k.hover);
        text = c (k.text); dim = c (k.dim); faint = c (k.faint); blue = c (k.accent); gold = c (k.highlight);
        knobTop = c (k.knobTop); knobBottom = c (k.knobBottom); knobFace = c (k.knobFace); knobPointer = c (k.knobPointer);
        knobRing = c (k.knobRing); badge = c (k.badge); well = c (k.well); thumb = c (k.thumb);
        wallBackTop = c (k.wallBackTop); wallBackBottom = c (k.wallBackBottom); wallSideNear = c (k.wallSideNear);
        wallSideFar = c (k.wallSideFar); floorFar = c (k.floorFar); floorNear = c (k.floorNear);
        shadow = k.shadow; ringWidth = k.ringWidth; skinIndex = index;
    }
}

juce::Font uiFont (float h, bool bold = false);

//==============================================================================
class ProRLook : public juce::LookAndFeel_V4
{
public:
    ProRLook();
    void refreshColours();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos, float start, float end, juce::Slider&) override;
    void drawLinearSlider (juce::Graphics&, int x, int y, int w, int h, float pos, float minPos, float maxPos,
                           juce::Slider::SliderStyle, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool over, bool down) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool over, bool down) override;
    void drawComboBox (juce::Graphics&, int w, int h, bool down, int bx, int by, int bw, int bh, juce::ComboBox&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getPopupMenuFont() override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    float uiScale = 1.0f;
};

//==============================================================================
class Knob : public juce::Component, private juce::Slider::Listener
{
public:
    Knob (StageDeckProcessor&, const juce::String& paramId, const juce::String& title,
          const juce::String& lo, const juce::String& hi, bool big = false);
    ~Knob() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseEnter (const juce::MouseEvent&) override { repaint(); }
    void mouseExit (const juce::MouseEvent&) override { repaint(); }
    void mouseUp (const juce::MouseEvent&) override { repaint(); }

    juce::Slider slider;
private:
    void sliderValueChanged (juce::Slider*) override { repaint(); }
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    juce::String title, lo, hi;
    bool big;
};

//==============================================================================
class StageView : public juce::Component
{
public:
    explicit StageView (StageDeckProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

    std::function<void()> onIconMenu;
    float uiScale = 1.0f;

private:
    struct Item { int id; bool own; juce::String name; juce::Colour trackCol; int icon; float x, d, h; };
    juce::Array<Item> collectItems() const;

    float scaleAt (float d) const { return 1.0f / (1.0f + k * d); }
    juce::Point<float> project (float x, float d, float h) const;
    float visualHeight (float heightParam) const;   // 0..1 of the wall height, in real metres
    float heightFromVisual (float v) const;
    bool floorFromScreen (juce::Point<float> p, float& x, float& d) const;
    float badgeRadius (float d) const { return 30.0f * uiScale * (0.55f + 0.45f * scaleAt (d) / scaleAt (0.0f)); }
    int hitTestItem (juce::Point<float> p, Item& out) const;

    StageDeckProcessor& proc;
    float cx = 0, frontY = 0, halfW = 0, vpY = 0, wallH = 0, k = 0.85f;
    juce::Rectangle<float> area;

    // drag state
    enum class Drag { none, own, other } drag = Drag::none;
    int dragId = 0;
    juce::Point<float> grabOffset, lastMouse;
    float dragX = 0, dragD = 0, dragH = 0;
    bool heightMode = false;
};

//==============================================================================
class InfoPanel : public juce::Component
{
public:
    void paint (juce::Graphics&) override;
    void setScene (const stage::Scene& s, double fs, bool send) { scene = s; sampleRate = fs; sendMode = send; repaint(); }
    float uiScale = 1.0f;
private:
    bool sendMode = false;
    stage::Scene scene;
    double sampleRate = 48000.0;
};

//==============================================================================
class StageDeckEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit StageDeckEditor (StageDeckProcessor&);
    ~StageDeckEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void showIconMenu();
    void applyRoomPreset (int index);
    void setSkin (int index, bool save);
    void checkSkinFile();

    StageDeckProcessor& proc;
    ProRLook look;

    Knob brightness, roomSize, reverb, decay, distLevel, width, mix, output;
    StageView stage;
    InfoPanel info;
    juce::Slider heightSlider, lrSlider, distSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> heightAttachment, lrAttachment, distAttachment;
    juce::ComboBox skinBox;
    juce::Time skinFileTime;
    int skinPoll = 0;
    juce::TextButton iconButton;
    juce::ComboBox roomPresets;
    juce::ToggleButton showOthers { STAGEDECK_SEND ? "Show other tracks" : "Show other StageDeck tracks" };
   #if STAGEDECK_SEND
    juce::ComboBox tailMode;
    juce::ToggleButton linkRoom { "Link room" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> tailAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> linkAttachment;
   #endif

    juce::Rectangle<int> headerArea, knobArea, middleArea, bottomArea, heightArea, lrArea, distArea;
    float sc = 1.0f;
    int lastIcon = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StageDeckEditor)
};
