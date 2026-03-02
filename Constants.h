#pragma once
#include <SFML/Graphics.hpp>

namespace Config {
	inline const float MIN_ZOOM = 0.6f;
	inline const float MAX_ZOOM = 2.f;

	inline const float BODY_RADIUS = 65.f;
	inline const float CONTACT_DISTANCE = BODY_RADIUS * 2;

	inline const float BASELINE_Y = 500.f;
	inline const float LINE_THICKNESS = 3.f;
	inline const float BODY_OUTLINE_THICKNESS = -3.f;

	inline const sf::Angle INCLINATION_ANGLE(sf::degrees(-45));

	inline const sf::Color BASELINE_COLOR = sf::Color(255,255,255);
	inline const sf::Color BG_COLOR(5,5,10);

	inline float DEFAULT_BTN_OUTLINE_THICKNESS = 2.f;
	inline const sf::Color DEFAULT_BTN_FILL_COLOR = sf::Color(124, 141, 200);
	inline const sf::Color DEFAULT_BTN_OUTLINE_COLOR = sf::Color(sf::Color::White);
}

enum class TextAlign {
	TopLeft, TopCenter,
	MiddleCenter,
	BottomLeft, BottomCenter
};