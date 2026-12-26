#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <S87Fonts.h>

// The fonts of the suite (Barlow Condensed for words, JetBrains Mono for numbers, both SIL OFL) and its level colours.
namespace s87
{
inline juce::Typeface::Ptr face (int k)
{
    static const juce::Typeface::Ptr f[3] = { juce::Typeface::createSystemTypefaceFor (s87fonts::BarlowCondensedSemiBold_ttf, s87fonts::BarlowCondensedSemiBold_ttfSize),
                                              juce::Typeface::createSystemTypefaceFor (s87fonts::BarlowCondensedBold_ttf, s87fonts::BarlowCondensedBold_ttfSize),
                                              juce::Typeface::createSystemTypefaceFor (s87fonts::JetBrainsMonoRegular_ttf, s87fonts::JetBrainsMonoRegular_ttfSize) };
    return f[k];
}
// Barlow Condensed is narrow: a bit taller gives the same reading size.
inline juce::Font words (float h, bool bold = false, float kern = 0.0f)
{ juce::Font f (juce::FontOptions (face (bold ? 1 : 0)).withHeight (h * 1.2f)); if (kern > 0.0f) f.setExtraKerningFactor (kern); return f; }
inline juce::Font numbers (float h) { return juce::Font (juce::FontOptions (face (2)).withHeight (h)); }

// Level bar: blue up to -12 dB, purple up to 0 dB, pink at 0 dB. The colours sit at fixed levels.
inline void levelBar (juce::Graphics& g, juce::Rectangle<float> track, float db, float lo, float hi = 0.0f, bool horizontal = false)
{
    struct Zone { float a, b; juce::uint32 c; }; const Zone zones[3] = { { lo, -12.0f, 0xff6CC9F5 }, { -12.0f, -0.05f, 0xffA43DFF }, { -0.05f, juce::jmax (hi, 0.0f), 0xffFF1383 } };
    auto at = [&] (float d) { return juce::jlimit (0.0f, 1.0f, (d - lo) / (hi - lo)); };
    for (const auto& z : zones)
    {
        const float a = at (z.a), b = at (juce::jmin (db, z.b)); if (db <= z.a) break;
        g.setColour (juce::Colour (z.c));
        if (horizontal) g.fillRect (track.getX() + a * track.getWidth(), track.getY(), (b - a) * track.getWidth(), track.getHeight());
        else            g.fillRect (track.getX(), track.getBottom() - b * track.getHeight(), track.getWidth(), (b - a) * track.getHeight());
    }
    if (db >= -0.05f) { g.setColour (juce::Colour (0xffFF1383)); if (horizontal) g.fillRect (track.getRight() - 3.0f, track.getY(), 3.0f, track.getHeight()); else g.fillRect (track.getX(), track.getY(), track.getWidth(), 3.0f); }
}

// Knobs, menus and text in the Purple Soda Pop look of the suite.
class SodaLook : public juce::LookAndFeel_V4
{
public:
    explicit SodaLook (juce::Colour accentColour = juce::Colour (0xff02EBBA)) : accent (accentColour)
    {
        using C = juce::Colour; const C ink (0xfff4f5f7), line (0xff3a3d46), field (0xff0c0d10);
        setColour (juce::ResizableWindow::backgroundColourId, C (0xff101114)); setColour (juce::Label::textColourId, ink);
        setColour (juce::ComboBox::backgroundColourId, field); setColour (juce::ComboBox::outlineColourId, line); setColour (juce::ComboBox::textColourId, ink); setColour (juce::ComboBox::arrowColourId, ink); setColour (juce::ComboBox::focusedOutlineColourId, accent);
        setColour (juce::PopupMenu::backgroundColourId, C (0xff15161a)); setColour (juce::PopupMenu::textColourId, ink); setColour (juce::PopupMenu::highlightedBackgroundColourId, C (0xff241238)); setColour (juce::PopupMenu::highlightedTextColourId, C (0xffE1CBF4));
        setColour (juce::TextEditor::backgroundColourId, field); setColour (juce::TextEditor::outlineColourId, line); setColour (juce::TextEditor::focusedOutlineColourId, accent); setColour (juce::TextEditor::textColourId, ink);
        setColour (juce::TextButton::buttonColourId, C (0xff1b1c21)); setColour (juce::TextButton::textColourOffId, ink);
        setColour (juce::TooltipWindow::backgroundColourId, C (0xff0a0a0c)); setColour (juce::TooltipWindow::textColourId, ink); setColour (juce::TooltipWindow::outlineColourId, C (0xffCD92FE));
        setColour (juce::ScrollBar::thumbColourId, line);
    }
    juce::Font getComboBoxFont (juce::ComboBox&) override { return words (13.0f); }
    juce::Font getPopupMenuFont() override { return words (14.0f); }
    juce::Font getTextButtonFont (juce::TextButton&, int) override { return words (13.0f, true); }
    juce::Font getAlertWindowTitleFont() override { return words (17.0f, true); }
    juce::Font getAlertWindowMessageFont() override { return words (14.0f); }
    juce::Font getAlertWindowFont() override { return words (13.0f); }
    void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider&) override
    {
        const auto c = juce::Rectangle<int> (x, y, w, h).toFloat().getCentre(); const float R = (float) juce::jmin (w, h) * 0.5f - 3.0f, ang = a0 + pos * (a1 - a0);
        const juce::PathStrokeType st (3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded);
        juce::Path t; t.addCentredArc (c.x, c.y, R, R, 0.0f, a0, a1, true); g.setColour (juce::Colour (0xff33353d)); g.strokePath (t, st);
        if (pos > 0.002f) { juce::Path v; v.addCentredArc (c.x, c.y, R, R, 0.0f, a0, ang, true); g.setColour (accent); g.strokePath (v, st); }
        const float k = R - 3.0f; g.setGradientFill (juce::ColourGradient (juce::Colour (0xff33363f), c.x - 0.3f * k, c.y - 0.4f * k, juce::Colour (0xff23252c), c.x + 0.8f * k, c.y + 0.8f * k, true)); g.fillEllipse (c.x - k, c.y - k, 2 * k, 2 * k);
        g.setColour (juce::Colour (0xff3a3d48)); g.drawEllipse (c.x - k + 0.5f, c.y - k + 0.5f, 2 * k - 1, 2 * k - 1, 1.0f);
        juce::Path p; p.addRoundedRectangle (-1.25f, -k + 2.0f, 2.5f, k * 0.6f, 1.0f); g.setColour (juce::Colour (0xfff4f5f7)); g.fillPath (p, juce::AffineTransform::rotation (ang).translated (c.x, c.y));
    }
private:
    juce::Colour accent;
};
}
