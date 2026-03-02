#include "CheckBox.h"

CheckBox::CheckBox(const CheckBoxSettings& settings) : Button(settings) {
    m_shape.setOutlineColor(sf::Color::Black);
    m_activeColor = settings.activeFillColor;
}

void CheckBox::handleEvent(const sf::Event& event, sf::Vector2f mousePos) {
    sf::FloatRect bounds = getTransform().transformRect(m_shape.getGlobalBounds());
    if (bounds.contains(mousePos)) {
        m_shape.setFillColor(lightenByAmount(m_isSelected ? m_activeColor : m_idleColor, 30));
        if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>()) {
            if (click->button == sf::Mouse::Button::Left) {
                m_isSelected = !m_isSelected;
                m_shape.setFillColor(m_isSelected ? m_activeColor : m_idleColor);
            }
        }
    }
    else {
        m_shape.setFillColor(m_isSelected ? m_activeColor : m_idleColor);
    }
}
bool CheckBox::isChecked() const {
    return m_isSelected;
}