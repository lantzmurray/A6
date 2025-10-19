#pragma once

#include <JuceHeader.h>

class L6LookAndFeel : public juce::LookAndFeel_V4
{
public:
    L6LookAndFeel();
    ~L6LookAndFeel() override;
    
    // Color scheme
    struct Colors
    {
        // Base colors (blue/grey + dark wood theme)
        static const juce::Colour background;
        static const juce::Colour surface;
        static const juce::Colour surfaceLight;
        static const juce::Colour surfaceDark;
        
        // Wood texture colors
        static const juce::Colour woodBase;
        static const juce::Colour woodDark;
        static const juce::Colour woodLight;
        static const juce::Colour woodAccent;
        
        // Blue accent colors
        static const juce::Colour bluePrimary;
        static const juce::Colour blueSecondary;
        static const juce::Colour blueLight;
        static const juce::Colour blueDark;
        
        // Text colors
        static const juce::Colour text;
        static const juce::Colour textSecondary;
        static const juce::Colour textDisabled;
        
        // Interactive colors
        static const juce::Colour highlight;
        static const juce::Colour focus;
        static const juce::Colour button;
        static const juce::Colour buttonHover;
        static const juce::Colour buttonPressed;
        
        // Slider colors
        static const juce::Colour sliderTrack;
        static const juce::Colour sliderThumb;
        static const juce::Colour sliderThumbHover;
        
        // Other UI colors
        static const juce::Colour panelBackground;
        static const juce::Colour tabBackground;
        static const juce::Colour tabSelected;
        static const juce::Colour presetBackground;
    };
    
    // Drawing methods
    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                         float sliderPos, float minSliderPos, float maxSliderPos,
                         const juce::Slider::SliderStyle style, juce::Slider& slider) override;
    
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                         float sliderPosProportional, float rotaryStartAngle,
                         float rotaryEndAngle, juce::Slider& slider) override;
    
    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                             const juce::Colour& backgroundColour,
                             bool shouldDrawButtonAsHighlighted,
                             bool shouldDrawButtonAsDown) override;
    
    void drawButtonText(juce::Graphics& g, juce::TextButton& button,
                       bool shouldDrawButtonAsHighlighted,
                       bool shouldDrawButtonAsDown) override;
    
    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                         bool shouldDrawButtonAsHighlighted,
                         bool shouldDrawButtonAsDown) override;
    
    void drawComboBox(juce::Graphics& g, int width, int height,
                     bool isButtonDown,
                     int buttonX, int buttonY,
                     int buttonW, int buttonH,
                     juce::ComboBox& box) override;
    
    void drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area,
                          bool isSeparator, bool isActive, bool isHighlighted,
                          bool isTicked, bool hasSubMenu, const juce::String& text,
                          const juce::String& shortcutKeyText,
                          const juce::Drawable* icon, const juce::Colour* textColour) override;
    
    void drawTabButton(juce::Graphics& g, juce::TabBarButton& button,
                      bool isMouseOver, bool isMouseDown) override;
    
    void drawTabAreaBehindFrontButton(juce::Graphics& g, juce::TabbedButtonBar& tabBar,
                                     juce::Rectangle<int>& area) override;
    
    void drawTableHeaderBackground(juce::Graphics& g, juce::TableHeaderComponent& header) override;
    
    void drawTableHeaderColumn(juce::Graphics& g, const juce::String& columnName,
                              juce::TableHeaderComponent& header,
                              int columnId, int width, int height,
                              bool isMouseOver, bool isMouseDown,
                              int columnFlags) override;
    
    // Font methods
    juce::Font getLabelFont(juce::Label& label) override;
    juce::Font getTextButtonFont(juce::TextButton&, int buttonHeight) override;
    juce::Font getComboBoxFont(juce::ComboBox& box) override;
    juce::Font getPopupMenuFont() override;
    juce::Font getTabButtonFont(juce::TabBarButton&, int buttonHeight) override;
    
    // Layout methods
    juce::BorderSize<int> getLabelBorderSize(juce::Label& label) override;
    juce::BorderSize<int> getButtonBorderSize(juce::Button& button) override;
    juce::BorderSize<int> getComboBoxBorderSize(juce::ComboBox& box) override;
    
    // Component creation
    std::unique_ptr<juce::Slider> createSlider(juce::Slider::SliderStyle style,
                                              juce::Slider::TextEntryBoxPosition position);
    
    std::unique_ptr<juce::Button> createButton(const juce::String& text);
    
    std::unique_ptr<juce::ToggleButton> createToggleButton(const juce::String& text);
    
    std::unique_ptr<juce::ComboBox> createComboBox(const juce::String& text);
    
    std::unique_ptr<juce::Label> createLabel(const juce::String& text, const juce::String& suffix = "");
    
    // Wood texture
    juce::Image createWoodTexture(int width, int height);
    
private:
    // Fonts
    juce::Font regularFont;
    juce::Font mediumFont;
    juce::Font boldFont;
    
    // Wood texture cache
    juce::Image woodTexture;
    bool woodTextureValid;
    
    // Drawing helpers
    void drawWoodPanel(juce::Graphics& g, const juce::Rectangle<int>& bounds);
    void drawBlueAccent(juce::Graphics& g, const juce::Rectangle<int>& bounds);
    void drawSliderTrack(juce::Graphics& g, const juce::Rectangle<float>& trackBounds);
    void drawSliderThumb(juce::Graphics& g, const juce::Rectangle<float>& thumbBounds, bool isHovered);
    
    // Color utilities
    juce::Colour getWoodColorForPosition(float x, float y) const;
    juce::Colour adjustColorForTheme(const juce::Colour& baseColor) const;
};