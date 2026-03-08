#include "InputBox.h"

InputBox::InputBox(const InputBoxSettings& settings) : Button(settings) {
    m_buffer = settings.str;
    m_shape.setFillColor(sf::Color::White);
    m_shape.setOutlineColor(sf::Color::Black);

    m_canBeNegative = settings.canBeNegative;
    m_minValue = settings.minValue;
    m_maxValue = settings.maxValue;
    m_isSelected = false;
}

void InputBox::updateDisplayText() {
    this->m_str = m_buffer + (m_isSelected ? L"|" : L"");
}

void InputBox::formatInput() {
    if (m_buffer.ends_with('.')) {
        m_buffer.pop_back();
    }
    else if (m_buffer == L"0" || m_buffer == L"") {
        if (m_canBeNegative == false) {
            m_buffer = L"0.02";
        }
        else{
            m_buffer = L"0";
        }
    }
}
void InputBox::handleEvent(const sf::Event& event, sf::Vector2f mousePos) {
    if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        sf::FloatRect bounds = getTransform().transformRect(m_shape.getGlobalBounds());
        if (bounds.contains(mousePos)) {
            m_isSelected = true;
        }
        else {
            m_isSelected = false;
            formatInput();
        }
        updateDisplayText();
    }

    if (m_isSelected) {
        if (const auto* textEntered = event.getIf<sf::Event::TextEntered>()) {
            if (textEntered->unicode == 8) { // Backspace
                if (!m_buffer.empty()) m_buffer.pop_back();
            }
            else if (textEntered->unicode == 13) { // Enter
                m_isSelected = false;
                formatInput();
            }
            else if (textEntered->unicode >= '0' && textEntered->unicode <= '9' && (m_buffer.find('0') != 0 || m_buffer.find('.') == 1)) {
                if (m_buffer.length() < 6) {
                    m_buffer += static_cast<wchar_t>(textEntered->unicode);
                    if (std::stof(m_buffer) > m_maxValue) {
                        m_buffer = std::to_wstring(static_cast<int>(m_maxValue));
                    }
                    if (std::stof(m_buffer) < m_minValue) {
                        m_buffer = std::to_wstring(static_cast<int>(m_minValue));
                    }
                }
            }
            else if (textEntered->unicode == '.' && m_buffer.find('.') == std::wstring::npos && m_buffer.size() > 0) {
                m_buffer += static_cast<wchar_t>(textEntered->unicode);
            }
            else if (textEntered->unicode == '-' && m_buffer.size() == 0 && m_canBeNegative == true) {
                m_buffer += static_cast<wchar_t>(textEntered->unicode);
            }
            updateDisplayText();
        }
    }
}

float InputBox::getValue() const {
    try { return std::stof(m_buffer); }
    catch (...) { return 0.f; }
}