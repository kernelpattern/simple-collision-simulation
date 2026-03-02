#pragma once
#include "Utils.h"
#include "Button.h"

struct CheckBoxSettings : ButtonSettings {
	sf::Color activeFillColor = sf::Color::Green;
};

class CheckBox : public Button{
public:
	CheckBox(const CheckBoxSettings& settings);

	void handleEvent(const sf::Event& event, sf::Vector2f mousePos);
	bool isChecked() const;

private:
	bool m_isSelected = false;
	sf::Color m_activeColor = sf::Color::Green;
};

