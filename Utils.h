#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <sstream>
#include <optional>
#include "CircleBody.h"
#include "Constants.h"
sf::RectangleShape setupPanel(sf::RenderWindow& window, float height, sf::Color idleFillColor, sf::Color outlineColor);
void setDefaultText(sf::Text& text, unsigned int characterSize, sf::Color m_color);
void drawText(sf::RenderWindow& window, sf::Text& text, std::wstringstream& ss, sf::Vector2f position, TextAlign allign = TextAlign::TopLeft);
void drawText(sf::RenderTarget& target, sf::Text& text, std::wstringstream& ss, sf::FloatRect bounds, sf::RenderStates states, TextAlign allign = TextAlign::MiddleCenter);
sf::Color lightenByAmount(sf::Color color, int amount);
sf::Color lightenByFactor(sf::Color color, float factor);
void updateBodies(bool& isTouched, CircleBody& body1, CircleBody& body2, float deltaTime, bool isElastic, float v1Prime, float v2Prime);