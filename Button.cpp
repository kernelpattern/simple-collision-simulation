#include "Button.h"
Button::Button(const ButtonSettings& settings) : m_font(), m_text(m_font) {
    m_shape.setSize(settings.size);
    m_idleColor = settings.idleFillColor;
    m_shape.setFillColor(m_idleColor);
    m_shape.setOutlineThickness(settings.thickness);
    m_shape.setOutlineColor(settings.outlineColor);
	this->setPosition(settings.position);
    try {
        if (!m_font.openFromFile("assets/fonts/arial/arial.ttf")) {
            throw "Error: Font for button text not found";
        }
    }
    catch (const char* errorMessage) {
        std::cout << errorMessage;
    }
    setDefaultText(m_text, 20, sf::Color(28, 38, 20));
    m_str = settings.str;
}
bool Button::updateStatus(const sf::Event& event, sf::Vector2f mousePos) {
    sf::FloatRect bounds = getTransform().transformRect(m_shape.getGlobalBounds());
    if (bounds.contains(mousePos)) {
        m_shape.setFillColor(lightenByFactor(m_idleColor, 1.2));
        if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>()) {
            return click->button == sf::Mouse::Button::Left;
        }
    }
    else{
        m_shape.setFillColor(m_idleColor);
    }
    return false;
}
void Button::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    // states.transform содержит матрицу, измененную через move() или setPosition()
    states.transform *= getTransform();
    target.draw(m_shape, states);
    std::wstringstream ss;
    ss << m_str;
    sf::FloatRect localBounds({ 0.f, 0.f }, m_shape.getSize());
    drawText(target, m_text, ss, localBounds, states, TextAlign::MiddleCenter);
}