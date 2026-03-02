#include "Constants.h"
#include "UI_line.h"
#include "Utils.h"

void setupLine(sf::RectangleShape& line) {
    line.setSize({ 1000000, Config::LINE_THICKNESS});
    line.setFillColor(Config::BASELINE_COLOR);
    line.setPosition(sf::Vector2f(-500000, Config::BASELINE_Y + Config::BODY_RADIUS));
}

void drawSmartHatching(sf::RenderWindow& window, const sf::View& view) {
    float step = 30.f;
    float hatchLen = 65.f;
    float angleShift = hatchLen / tan(Config::INCLINATION_ANGLE.asRadians());

    float left = view.getCenter().x - view.getSize().x / 2.0f - (Config::INCLINATION_ANGLE.wrapSigned().asRadians() > 0 ? step : 0);
    float right = view.getCenter().x + view.getSize().x / 2.0f + (Config::INCLINATION_ANGLE.wrapSigned().asRadians() < 0 ? step : 0);

    float startX = std::floor(left / step) * step;

    sf::VertexArray lines(sf::PrimitiveType::Lines);

    for (float x = startX; x <= right; x += step) {
        // Создаем вершины явно через конструктор sf::Vertex(position, color)
        for (int i = 0; i < 3; i++) {
            // Верхняя точка
            sf::Vertex top;
            top.position = sf::Vector2f(x + i, Config::BASELINE_Y + Config::BODY_RADIUS + Config::LINE_THICKNESS/2);
            top.color = Config::BASELINE_COLOR;

            // Нижняя точка
            sf::Vertex bottom;
            bottom.position = sf::Vector2f(x + i + angleShift, Config::BASELINE_Y + Config::BODY_RADIUS + Config::LINE_THICKNESS/2 + hatchLen);
            bottom.color = sf::Color::Transparent; // Или Config::BASELINE_COLOR, если хочешь четкий штрих

            lines.append(top);
            lines.append(bottom);
        }
    }

    window.draw(lines);
}

void setupGroundFill(sf::RectangleShape& groundFill, sf::Color m_color) {
    groundFill.setSize(sf::Vector2f(1000000, 1000000 - Config::BASELINE_Y));
    groundFill.setFillColor(sf::Color(m_color));
    groundFill.setPosition(sf::Vector2f(-500000, Config::BASELINE_Y + Config::BODY_RADIUS));
}

void setupFullLineUI(sf::RectangleShape& line, sf::RectangleShape& groundFill, sf::Color groundFillColor) {
    setupLine(line);
    setupGroundFill(groundFill, groundFillColor);
}