#pragma once
#include <SFML/Graphics.hpp>

class CircleBody : public sf::Drawable, public sf::Transformable {
public:
    // Конструктор
    CircleBody(float m_mass, float m_velocity, float position, sf::Color m_color, sf::Color outlineColor);

    // Методы управления
    void moveX(float dx);
    void setVelocity(float v);
    void setMass(float m);
    void setPositionX(float pos);

    // Геттеры
    float getVelocity() const;
    float getMass() const;
    float getImpulse() const;
    float getPositionX() const;

private:

    void updateImpulse();
    // Логика отрисовки
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    sf::CircleShape m_shape;

    float m_velocity;
    float m_mass;
    float m_impulse = m_mass * m_velocity;
};