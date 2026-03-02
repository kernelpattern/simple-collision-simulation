#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>	
#include "Constants.h"
#include "Utils.h"
#pragma once

struct ButtonSettings {
	sf::Vector2f size = { 200.f, 60.f };
	sf::Vector2f position = { 0.f, 0.f };
	std::wstring str;
	sf::Color idleFillColor = Config::DEFAULT_BTN_FILL_COLOR;
	float thickness = Config::DEFAULT_BTN_OUTLINE_THICKNESS;
	sf::Color outlineColor = Config::DEFAULT_BTN_OUTLINE_COLOR;
};

class Button : public sf::Drawable, public sf::Transformable
{
public:
	Button(const ButtonSettings& settings);

	bool updateStatus(const sf::Event& event, sf::Vector2f mousePos);
protected:
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
	sf::RectangleShape m_shape;
	sf::Color m_idleColor;
	sf::Font m_font;
	mutable sf::Text m_text;
	std::wstring m_str;
};

