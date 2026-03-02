#include "Utils.h"

sf::RectangleShape setupPanel(sf::RenderWindow& window, float height, sf::Color idleFillColor, sf::Color outlineColor) {
    sf::RectangleShape panel(sf::Vector2f(window.getSize().x, height));
    panel.setFillColor(idleFillColor);
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(outlineColor);
    return panel;
}

void setDefaultText(sf::Text& text, unsigned int characterSize, sf::Color m_color) {

    text.setCharacterSize(characterSize);
    text.setFillColor(m_color);
}

std::vector<std::wstring> parseLines(std::wstringstream& ss) {
    std::wstring line;
    std::vector<std::wstring> lines;
    while (std::getline(ss, line, L'\n')) {
        lines.push_back(line);
    }
    return lines;
}
void alignLine(sf::Text& text, sf::FloatRect bounds, TextAlign allign) {
    switch (allign) {
    case TextAlign::TopLeft:
        text.setOrigin({ bounds.position.x, bounds.position.y });
        break;
    case TextAlign::TopCenter:
        text.setOrigin({ bounds.position.x + (bounds.size.x / 2.f), bounds.position.y });
        break;
    case TextAlign::MiddleCenter:
        text.setOrigin({ bounds.position.x + (bounds.size.x / 2.f), bounds.position.y + (bounds.size.y / 2) });
        break;
    case TextAlign::BottomLeft:
        text.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y });
        break;
    case TextAlign::BottomCenter:
        text.setOrigin({ bounds.position.x + (bounds.size.x / 2.f), bounds.position.y + bounds.size.y });
        break;
    }
}
void applyVerticalOffset(float& currentY, float lineCount, float spacing, TextAlign allign) {
    switch (allign) {
    case TextAlign::BottomLeft:
    case TextAlign::BottomCenter:
        currentY -= lineCount * spacing;
        break;
    case TextAlign::MiddleCenter:
        currentY -= lineCount * spacing * 0.5;
        break;
    }
}
void drawText(sf::RenderWindow& window, sf::Text& text, std::wstringstream& ss, sf::Vector2f position, TextAlign allign) {
    float currentY = position.y;
    float spacing = text.getFont().getLineSpacing(text.getCharacterSize());
    std::vector<std::wstring> lines = parseLines(ss);
    applyVerticalOffset(currentY, lines.size() - 1, spacing, allign);
    for (const auto& l : lines) {
        text.setString(l);
        sf::FloatRect bounds = text.getLocalBounds();
        alignLine(text, bounds, allign);
        text.setPosition({ position.x, currentY });
        currentY += text.getCharacterSize() * 1.1;
        window.draw(text);
    }
    ss.str(L"");
    ss.clear();
}

void drawText(sf::RenderTarget& target, sf::Text& text, std::wstringstream& ss, sf::FloatRect bounds, sf::RenderStates states, TextAlign allign) {
    float currentY = bounds.position.y;
    float spacing = text.getCharacterSize() + 3.f;
    std::vector<std::wstring> lines = parseLines(ss);
    applyVerticalOffset(currentY, lines.size() - 1, spacing, allign);
    for (const auto& l : lines) {
        text.setString(l);
        sf::FloatRect textLocalBounds = text.getLocalBounds();
        float textWidth = textLocalBounds.size.x;
        float centerX = bounds.position.x + (bounds.size.x - textWidth) / 2.f;
        text.setPosition({ centerX - textLocalBounds.position.x, currentY});
        target.draw(text, states);
        currentY += spacing;
    }
    ss.str(L"");
    ss.clear();
}

sf::Color lightenByAmount(sf::Color color, int amount) {
    return sf::Color(std::min(color.r + amount, 255), std::min(color.g + amount, 255), std::min(color.b + amount, 255));
}
sf::Color lightenByFactor(sf::Color color, float factor) {
    return sf::Color(std::min(color.r * factor, 255.f), std::min(color.g * factor, 255.f), std::min(color.b * factor, 255.f));
}

void updateBodies(bool& isTouched, CircleBody& body1, CircleBody& body2, float deltaTime, bool isElastic, float v1Prime, float v2Prime) {
    float d = abs(body1.getPositionX() - body2.getPositionX());
    if (d <= Config::CONTACT_DISTANCE && isTouched == false)
    {
        body1.setPositionX(body2.getPositionX() - Config::CONTACT_DISTANCE);
        isTouched = true;
        body1.setVelocity(v1Prime);
        body2.setVelocity(v2Prime);
    }
    body1.move(sf::Vector2f(body1.getVelocity() * deltaTime, 0.f));
    body2.move(sf::Vector2f(body2.getVelocity() * deltaTime, 0.f));
}