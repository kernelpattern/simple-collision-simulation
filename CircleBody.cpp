#include "CircleBody.h"
#include "Constants.h"

CircleBody::CircleBody(float m_mass, float m_velocity, float position, sf::Color m_color, sf::Color outlineColor) : m_mass(m_mass), m_velocity(m_velocity)
{
    m_shape.setRadius(Config::BODY_RADIUS);
    m_shape.setOrigin({Config::BODY_RADIUS, Config::BODY_RADIUS});
    m_shape.setFillColor(m_color);
    m_shape.setOutlineThickness(Config::BODY_OUTLINE_THICKNESS);
    m_shape.setOutlineColor(outlineColor);
    m_shape.setPointCount(100);
    // Позиция самого объекта CircleBody
    this->setPosition({ position, Config::BASELINE_Y});

    // shape внутри объекта всегда стоит в (0, 0)
    m_shape.setPosition({ 0.f, 0.f });
}

void CircleBody::moveX(float dx) {
    // Встроенный метод move от sf::Transformable
    this->move({ dx, 0.f });
}


void CircleBody::setVelocity(float v) {
    m_velocity = v;
    updateImpulse();
}

void CircleBody::setMass(float m){
    m_mass = m;
    updateImpulse();
}

void CircleBody::setPositionX(float pos) {
    this->setPosition({ pos, this->getPosition().y });
}

float CircleBody::getVelocity() const {
    return m_velocity;
}

float CircleBody::getMass() const {
    return m_mass;
}

float CircleBody::getImpulse() const {
    return m_impulse;
}

float CircleBody::getPositionX() const {
    // Координата X из Transformable
    return this->getPosition().x;
}

void CircleBody::updateImpulse() {
    m_impulse = m_mass * m_velocity;
}

void CircleBody::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    // states.transform содержит матрицу, измененную через move() или setPosition()
    states.transform *= getTransform();
    target.draw(m_shape, states);
}