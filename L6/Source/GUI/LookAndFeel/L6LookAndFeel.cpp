#include "L6LookAndFeel.h"

// Color definitions
const juce::Colour L6LookAndFeel::Colors::background = juce::Colour(25, 28, 35);
const juce::Colour L6LookAndFeel::Colors::surface = juce::Colour(35, 38, 45);
const juce::Colour L6LookAndFeel::Colors::surfaceLight = juce::Colour(45, 48, 55);
const juce::Colour L6LookAndFeel::Colors::surfaceDark = juce::Colour(25, 28, 35);

const juce::Colour L6LookAndFeel::Colors::woodBase = juce::Colour(45, 30, 20);
const juce::Colour L6LookAndFeel::Colors::woodDark = juce::Colour(35, 20, 10);
const juce::Colour L6LookAndFeel::Colors::woodLight = juce::Colour(55, 40, 30);
const juce::Colour L6LookAndFeel::Colors::woodAccent = juce::Colour(65, 50, 40);

const juce::Colour L6LookAndFeel::Colors::bluePrimary = juce::Colour(70, 130, 180);
const juce::Colour L6LookAndFeel::Colors::blueSecondary = juce::Colour(100, 149, 237);
const juce::Colour L6LookAndFeel::Colors::blueLight = juce::Colour(135, 206, 250);
const juce::Colour L6LookAndFeel::Colors::blueDark = juce::Colour(25, 25, 112);

const juce::Colour L6LookAndFeel::Colors::text = juce::Colour(220, 220, 220);
const juce::Colour L6LookAndFeel::Colors::textSecondary = juce::Colour(170, 170, 170);
const juce::Colour L6LookAndFeel::Colors::textDisabled = juce::Colour(100, 100, 100);

const juce::Colour L6LookAndFeel::Colors::highlight = juce::Colour(100, 149, 237);
const juce::Colour L6LookAndFeel::Colors::focus = juce::Colour(70, 130, 180);
const juce::Colour L6LookAndFeel::Colors::button = juce::Colour(55, 58, 65);
const juce::Colour L6LookAndFeel::Colors::buttonHover = juce::Colour(65, 68, 75);
const juce::Colour L6LookAndFeel::Colors::buttonPressed = juce::Colour(45, 48, 55);

const juce::Colour L6LookAndFeel::Colors::sliderTrack = juce::Colour(45, 48, 55);
const juce::Colour L6LookAndFeel::Colors::sliderThumb = juce::Colour(70, 130, 180);
const juce::Colour L6LookAndFeel::Colors::sliderThumbHover = juce::Colour(100, 149, 237);

const juce::Colour L6LookAndFeel::Colors::panelBackground = juce::Colour(30, 33, 40);
const juce::Colour L6LookAndFeel::Colors::tabBackground = juce::Colour(40, 43, 50);
const juce::Colour L6LookAndFeel::Colors::tabSelected = juce::Colour(70, 130, 180);
const juce::Colour L6LookAndFeel::Colors::presetBackground = juce::Colour(35, 38, 45);

L6LookAndFeel::L6LookAndFeel()
    : woodTextureValid(false)
{
    // Set up fonts
    regularFont = juce::Font("Helvetica", 12.0f, juce::Font::plain);
    mediumFont = juce::Font("Helvetica", 14.0f, juce::Font::plain);
    boldFont = juce::Font("Helvetica", 14.0f, juce::Font::bold);
    
    // Set color scheme
    setColour(juce::ResizableWindow::backgroundColourId, Colors::background);
    setColour(juce::Slider::thumbColourId, Colors::sliderThumb);
    setColour(juce::Slider::trackColourId, Colors::sliderTrack);
    setColour(juce::Slider::backgroundColourId, Colors::surface);
    setColour(juce::Button::buttonColourId, Colors::button);
    setColour(juce::Button::buttonOnColourId, Colors::bluePrimary);
    setColour(juce::Button::textColourOffId, Colors::text);
    setColour(juce::Button::textColourOnId, Colors::text);
    setColour(juce::ComboBox::backgroundColourId, Colors::surface);
    setColour(juce::ComboBox::textColourId, Colors::text);
    setColour(juce::ComboBox::arrowColourId, Colors::textSecondary);
    setColour(juce::Label::textColourId, Colors::text);
    setColour(juce::TabbedComponent::backgroundColourId, Colors::surface);
    setColour(juce::TabbedComponent::outlineColourId, Colors::surfaceDark);
    setColour(juce::TabbedButtonBar::tabOutlineColourId, Colors::surfaceDark);
    setColour(juce::PopupMenu::backgroundColourId, Colors::surface);
    setColour(juce::PopupMenu::textColourId, Colors::text);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, Colors::highlight);
    setColour(juce::TableHeaderComponent::backgroundColourId, Colors::surfaceLight);
    setColour(juce::TableHeaderComponent::textColourId, Colors::text);
    setColour(juce::TableHeaderComponent::outlineColourId, Colors::surfaceDark);
}

L6LookAndFeel::~L6LookAndFeel()
{
}

void L6LookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                      float sliderPos, float minSliderPos, float maxSliderPos,
                                      const juce::Slider::SliderStyle style, juce::Slider& slider)
{
    juce::Rectangle<int> sliderBounds(x, y, width, height);
    
    if (style == juce::Slider::LinearHorizontal || style == juce::Slider::LinearBar)
    {
        juce::Rectangle<float> trackBounds(x, y + height * 0.4f, width, height * 0.2f);
        drawSliderTrack(g, trackBounds);
        
        juce::Rectangle<float> thumbBounds(sliderPos - 8.0f, y + height * 0.2f, 16.0f, height * 0.6f);
        drawSliderThumb(g, thumbBounds, slider.isMouseOver());
    }
    else if (style == juce::Slider::LinearVertical)
    {
        juce::Rectangle<float> trackBounds(x + width * 0.4f, y, width * 0.2f, height);
        drawSliderTrack(g, trackBounds);
        
        juce::Rectangle<float> thumbBounds(x + width * 0.2f, sliderPos - 8.0f, width * 0.6f, 16.0f);
        drawSliderThumb(g, thumbBounds, slider.isMouseOver());
    }
}

void L6LookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                     float sliderPosProportional, float rotaryStartAngle,
                                     float rotaryEndAngle, juce::Slider& slider)
{
    juce::Rectangle<int> sliderBounds(x, y, width, height);
    float radius = juce::jmin(width / 2.0f, height / 2.0f) - 4.0f;
    juce::Point<float> centre(x + width * 0.5f, y + height * 0.5f);
    
    // Draw background arc
    g.setColour(Colors::sliderTrack);
    g.drawEllipse(centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f, 2.0f);
    
    // Draw value arc
    juce::Path valueArc;
    valueArc.addArc(centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f,
                    rotaryStartAngle, rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle), true);
    
    g.setColour(Colors::sliderThumb);
    g.strokePath(valueArc, juce::PathStrokeType(3.0f));
    
    // Draw thumb
    float thumbRadius = 6.0f;
    float thumbAngle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
    juce::Point<float> thumbPos(centre.x + std::sin(thumbAngle) * (radius - thumbRadius),
                              centre.y - std::cos(thumbAngle) * (radius - thumbRadius));
    
    g.setColour(slider.isMouseOver() ? Colors::sliderThumbHover : Colors::sliderThumb);
    g.fillEllipse(thumbPos.x - thumbRadius, thumbPos.y - thumbRadius, thumbRadius * 2.0f, thumbRadius * 2.0f);
}

void L6LookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                         const juce::Colour& backgroundColour,
                                         bool shouldDrawButtonAsHighlighted,
                                         bool shouldDrawButtonAsDown)
{
    juce::Rectangle<int> buttonBounds = button.getLocalBounds();
    
    if (shouldDrawButtonAsDown)
        g.setColour(Colors::buttonPressed);
    else if (shouldDrawButtonAsHighlighted)
        g.setColour(Colors::buttonHover);
    else
        g.setColour(backgroundColour);
    
    g.fillRoundedRectangle(buttonBounds.toFloat(), 4.0f);
    
    // Draw blue accent for selected buttons
    if (button.getToggleState())
    {
        g.setColour(Colors::bluePrimary);
        g.drawRoundedRectangle(buttonBounds.toFloat().reduced(1.0f), 4.0f, 2.0f);
    }
}

void L6LookAndFeel::drawButtonText(juce::Graphics& g, juce::TextButton& button,
                                   bool shouldDrawButtonAsHighlighted,
                                   bool shouldDrawButtonAsDown)
{
    g.setColour(button.findColour(shouldDrawButtonAsDown ? juce::TextButton::textColourOnId
                                                         : juce::TextButton::textColourOffId));
    g.setFont(getTextButtonFont(button, button.getHeight()));
    g.drawText(button.getButtonText(), button.getLocalBounds(),
               juce::Justification::centred, true);
}

void L6LookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                     bool shouldDrawButtonAsHighlighted,
                                     bool shouldDrawButtonAsDown)
{
    drawButtonBackground(g, button, button.findColour(juce::ToggleButton::buttonColourId),
                        shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
    
    g.setColour(button.findColour(button.getToggleState() ? juce::ToggleButton::tickColourId
                                                          : juce::ToggleButton::textColourOffId));
    g.setFont(getToggleButtonFont(button, button.getHeight()));
    
    if (!button.getButtonText().isEmpty())
    {
        g.drawText(button.getButtonText(), button.getLocalBounds(),
                   juce::Justification::centred, true);
    }
}

void L6LookAndFeel::drawComboBox(juce::Graphics& g, int width, int height,
                                bool isButtonDown,
                                int buttonX, int buttonY,
                                int buttonW, int buttonH,
                                juce::ComboBox& box)
{
    juce::Rectangle<int> boxBounds(0, 0, width, height);
    
    g.setColour(box.findColour(juce::ComboBox::backgroundColourId));
    g.fillRoundedRectangle(boxBounds.toFloat(), 4.0f);
    
    g.setColour(box.findColour(juce::ComboBox::outlineColourId));
    g.drawRoundedRectangle(boxBounds.toFloat().reduced(1.0f), 4.0f, 1.0f);
    
    // Draw arrow
    juce::Path arrowPath;
    arrowPath.addTriangle(width - 15.0f, height * 0.3f,
                         width - 5.0f, height * 0.3f,
                         width - 10.0f, height * 0.7f);
    
    g.setColour(box.findColour(juce::ComboBox::arrowColourId));
    g.fillPath(arrowPath);
}

void L6LookAndFeel::drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area,
                                     bool isSeparator, bool isActive, bool isHighlighted,
                                     bool isTicked, bool hasSubMenu, const juce::String& text,
                                     const juce::String& shortcutKeyText,
                                     const juce::Drawable* icon, const juce::Colour* textColour)
{
    if (isHighlighted)
        g.fillAll(Colors::highlight);
    
    g.setColour(isActive ? (textColour ? *textColour : findColour(juce::PopupMenu::textColourId))
                         : findColour(juce::PopupMenu::textColourId).withAlpha(0.5f));
    
    if (!text.isEmpty())
    {
        g.setFont(getPopupMenuFont());
        g.drawText(text, area.reduced(10, 0), juce::Justification::left, true);
    }
    
    if (isTicked)
    {
        juce::Path tickPath;
        tickPath.addLineSegment(juce::Line<float>(area.getX() + 5.0f, area.getCentreY(),
                                               area.getX() + 12.0f, area.getCentreY()), 2.0f);
        tickPath.addLineSegment(juce::Line<float>(area.getX() + 12.0f, area.getCentreY(),
                                               area.getX() + 16.0f, area.getCentreY() - 4.0f), 2.0f);
        
        g.setColour(Colors::bluePrimary);
        g.strokePath(tickPath, juce::PathStrokeType(2.0f));
    }
}

void L6LookAndFeel::drawTabButton(juce::Graphics& g, juce::TabBarButton& button,
                                  bool isMouseOver, bool isMouseDown)
{
    juce::Rectangle<int> buttonBounds = button.getLocalBounds();
    
    if (button.getToggleState())
    {
        g.setColour(Colors::tabSelected);
        g.fillRect(buttonBounds);
        
        g.setColour(Colors::bluePrimary);
        g.drawLine(buttonBounds.getX(), buttonBounds.getBottom() - 1,
                  buttonBounds.getRight(), buttonBounds.getBottom() - 1);
    }
    else
    {
        g.setColour(Colors::tabBackground);
        g.fillRect(buttonBounds);
        
        if (isMouseOver)
        {
            g.setColour(Colors::surfaceLight);
            g.fillRect(buttonBounds);
        }
    }
    
    g.setColour(button.getToggleState() ? Colors::text : Colors::textSecondary);
    g.setFont(getTabButtonFont(button, buttonBounds.getHeight()));
    g.drawText(button.getButtonText(), buttonBounds,
               juce::Justification::centred, true);
}

void L6LookAndFeel::drawTabAreaBehindFrontButton(juce::Graphics& g, juce::TabbedButtonBar& tabBar,
                                                  juce::Rectangle<int>& area)
{
    g.setColour(Colors::surface);
    g.fillRect(area);
}

void L6LookAndFeel::drawTableHeaderBackground(juce::Graphics& g, juce::TableHeaderComponent& header)
{
    g.setColour(Colors::surfaceLight);
    g.fillRect(header.getLocalBounds());
}

void L6LookAndFeel::drawTableHeaderColumn(juce::Graphics& g, const juce::String& columnName,
                                          juce::TableHeaderComponent& header,
                                          int columnId, int width, int height,
                                          bool isMouseOver, bool isMouseDown,
                                          int columnFlags)
{
    juce::Rectangle<int> columnBounds(0, 0, width, height);
    
    if (isMouseOver)
        g.setColour(Colors::surface);
    else
        g.setColour(Colors::surfaceLight);
    
    g.fillRect(columnBounds);
    
    g.setColour(Colors::text);
    g.setFont(mediumFont);
    g.drawText(columnName, columnBounds.reduced(5, 0), juce::Justification::left, true);
}

juce::Font L6LookAndFeel::getLabelFont(juce::Label& label)
{
    return regularFont;
}

juce::Font L6LookAndFeel::getTextButtonFont(juce::TextButton&, int buttonHeight)
{
    return mediumFont;
}

juce::Font L6LookAndFeel::getComboBoxFont(juce::ComboBox& box)
{
    return regularFont;
}

juce::Font L6LookAndFeel::getPopupMenuFont()
{
    return regularFont;
}

juce::Font L6LookAndFeel::getTabButtonFont(juce::TabBarButton&, int buttonHeight)
{
    return mediumFont;
}

juce::BorderSize<int> L6LookAndFeel::getLabelBorderSize(juce::Label& label)
{
    return juce::BorderSize<int>(2);
}

juce::BorderSize<int> L6LookAndFeel::getButtonBorderSize(juce::Button& button)
{
    return juce::BorderSize<int>(4);
}

juce::BorderSize<int> L6LookAndFeel::getComboBoxBorderSize(juce::ComboBox& box)
{
    return juce::BorderSize<int>(4);
}

std::unique_ptr<juce::Slider> L6LookAndFeel::createSlider(juce::Slider::SliderStyle style,
                                                         juce::Slider::TextEntryBoxPosition position)
{
    auto slider = std::make_unique<juce::Slider>(style, position);
    slider->setLookAndFeel(this);
    return slider;
}

std::unique_ptr<juce::Button> L6LookAndFeel::createButton(const juce::String& text)
{
    auto button = std::make_unique<juce::TextButton>(text);
    button->setLookAndFeel(this);
    return button;
}

std::unique_ptr<juce::ToggleButton> L6LookAndFeel::createToggleButton(const juce::String& text)
{
    auto button = std::make_unique<juce::ToggleButton>(text);
    button->setLookAndFeel(this);
    return button;
}

std::unique_ptr<juce::ComboBox> L6LookAndFeel::createComboBox(const juce::String& text)
{
    auto comboBox = std::make_unique<juce::ComboBox>(text);
    comboBox->setLookAndFeel(this);
    return comboBox;
}

std::unique_ptr<juce::Label> L6LookAndFeel::createLabel(const juce::String& text, const juce::String& suffix)
{
    auto label = std::make_unique<juce::Label>(text, text + suffix);
    label->setLookAndFeel(this);
    return label;
}

juce::Image L6LookAndFeel::createWoodTexture(int width, int height)
{
    juce::Image woodImage(juce::Image::RGB, width, height, true);
    juce::Graphics g(woodImage);
    
    // Create wood grain pattern
    juce::Random random;
    
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            // Base wood color with variation
            float variation = random.nextFloat() * 0.2f - 0.1f;
            juce::Colour woodColor = getWoodColorForPosition(x, y).withMultipliedBrightness(1.0f + variation);
            
            // Add grain pattern
            if (random.nextFloat() < 0.1f)
                woodColor = woodColor.withMultipliedBrightness(0.9f);
            
            g.setColour(woodColor);
            g.setPixel(x, y);
        }
    }
    
    return woodImage;
}

void L6LookAndFeel::drawWoodPanel(juce::Graphics& g, const juce::Rectangle<int>& bounds)
{
    if (!woodTextureValid || woodTexture.getWidth() != bounds.getWidth() || woodTexture.getHeight() != bounds.getHeight())
    {
        woodTexture = createWoodTexture(bounds.getWidth(), bounds.getHeight());
        woodTextureValid = true;
    }
    
    g.drawImage(woodTexture, bounds.toFloat());
}

void L6LookAndFeel::drawBlueAccent(juce::Graphics& g, const juce::Rectangle<int>& bounds)
{
    juce::Rectangle<float> accentBounds = bounds.toFloat().reduced(2.0f);
    
    // Draw gradient accent
    juce::ColourGradient gradient(Colors::blueLight, accentBounds.getTopLeft(),
                                 Colors::blueDark, accentBounds.getBottomRight(), false);
    
    g.setGradientFill(gradient);
    g.drawRoundedRectangle(accentBounds, 4.0f, 2.0f);
}

void L6LookAndFeel::drawSliderTrack(juce::Graphics& g, const juce::Rectangle<float>& trackBounds)
{
    g.setColour(Colors::sliderTrack);
    g.fillRoundedRectangle(trackBounds, trackBounds.getHeight() * 0.5f);
}

void L6LookAndFeel::drawSliderThumb(juce::Graphics& g, const juce::Rectangle<float>& thumbBounds, bool isHovered)
{
    g.setColour(isHovered ? Colors::sliderThumbHover : Colors::sliderThumb);
    g.fillEllipse(thumbBounds);
    
    // Add highlight
    g.setColour(Colors::blueLight.withAlpha(0.3f));
    g.fillEllipse(thumbBounds.reduced(2.0f));
}

juce::Colour L6LookAndFeel::getWoodColorForPosition(float x, float y) const
{
    // Create subtle wood color variation based on position
    float variation = std::sin(x * 0.01f) * std::cos(y * 0.01f) * 0.1f;
    
    return Colors::woodBase.withMultipliedBrightness(1.0f + variation);
}

juce::Colour L6LookAndFeel::adjustColorForTheme(const juce::Colour& baseColor) const
{
    // Adjust color to fit the blue/grey + dark wood theme
    return baseColor;
}