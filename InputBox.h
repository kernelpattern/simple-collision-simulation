#pragma once
#include "Button.h"

struct InputBoxSettings : ButtonSettings {
    bool canBeNegative = false;
    float maxValue = 2000.f;
    float minValue = -2000.f;
};
class InputBox : public Button {
public:
    // Конструктор: принимает настройки и передает их в Button
    InputBox(const InputBoxSettings& settings);


    // Метод обработки событий (для SFML 3.0)
    void handleEvent(const sf::Event& event, sf::Vector2f mousePos);

    // Получение значения из текстового буфера
    float getValue() const;
    
private:
    bool m_isSelected = false; // Состояние фокуса
    bool m_canBeNegative = false;
    float m_maxValue = 9999;
    float m_minValue = -9999;
    std::wstring m_buffer;    // Текст, который вводит пользователь

    void formatInput();
    // Метод для обновления отображаемого текста (с курсором '|')
    void updateDisplayText();
};