#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include "Constants.h"
#include "CircleBody.h"
#include "Button.h"
#include "InputBox.h"
#include "CheckBox.h"
#include "Utils.h"
#include "UI_Line.h"

using namespace sf::Literals;
using std::cout;
using std::cin;
using std::endl;

int main()
{
    //sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Collisions", sf::Style::None);
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Collisions", sf::Style::None);
    window.setFramerateLimit(144);
    sf::View baseView = window.getDefaultView();
    baseView.setCenter({baseView.getSize().x / 2.0f, baseView.getSize().y / 2.5f});
    sf::View view = baseView;
    sf::View uiView = window.getDefaultView();
    float currentZoom = 1.f;
    float cameraSpeed = 6.0f;

    sf::Font font;
    if (!font.openFromFile("assets/fonts/Times New Roman/times.ttf")) {
        return -1;
    }
    
    sf::Text text(font);
    setDefaultText(text, 20, sf::Color::White);

    float initialv1 = 150.f, initialv2 = -250.f;

    float v1 = initialv1, v2 = initialv2;
    float m1 = 8.f, m2 = 7.f;
    float x1 = Config::BODY_RADIUS, x2 = 1000.f;
    float initialTime = 0.f;

    CircleBody body1(m1, v1, x1, sf::Color(252, 182, 193, 100), sf::Color(255, 182, 193));
    CircleBody body2(m2, v2, x2, sf::Color(144, 238, 144, 100), sf::Color(144, 238, 144));

    float v1Prime = (body1.getMass() * body1.getVelocity() + body2.getMass() * body2.getVelocity()) / (body1.getMass() + body2.getMass());
    float v2Prime = v1Prime;
    sf::RectangleShape line;
    sf::RectangleShape groundFill;
    sf::RectangleShape hatching;
    sf::Color groundFillColor(45,45,60);
    
    setupFullLineUI(line, groundFill, groundFillColor);

    sf::RectangleShape panel = setupPanel(window, 400.f, sf::Color(100, 100, 110), sf::Color(60, 60, 60));

    ButtonSettings restartBtnS;
    restartBtnS.position = { 30.f, 340.f };
    restartBtnS.size = { 150.f, 35.f };
    restartBtnS.str = L"Запуск";
    Button restartBtn(restartBtnS);

    ButtonSettings stopBtnS;
    stopBtnS.position = { 30.f, 280.f };
    stopBtnS.size = { 150.f, 35.f };
    stopBtnS.str = L"Стоп";
    Button stopBtn(stopBtnS);

    CheckBoxSettings elasticModeS;
    elasticModeS.position = { 225.f, 20.f };
    elasticModeS.size = { 25.f, 25.f };
    elasticModeS.idleFillColor = sf::Color(255, 80, 80);
    elasticModeS.activeFillColor = sf::Color(80, 255, 80);
    CheckBox elasticMode(elasticModeS);

    InputBoxSettings v1InputS;
    v1InputS.position = { 225.f, 110.f };
    v1InputS.size = { 70.f, 25.f };
    v1InputS.str = L"150";
    v1InputS.canBeNegative = true;
    InputBox v1Input(v1InputS);

    InputBoxSettings m1InputS;
    m1InputS.position = { 205.f, 155.f };
    m1InputS.size = { 70.f, 25.f };
    m1InputS.str = L"8";
    m1InputS.canBeNegative = false;
    m1InputS.maxValue = 9999;
    InputBox m1Input(m1InputS);

    InputBoxSettings v2InputS;
    v2InputS.position = { 225.f, 195.f };
    v2InputS.size = { 70.f, 25.f };
    v2InputS.str = L"-250";
    v2InputS.canBeNegative = true;
    InputBox v2Input(v2InputS);

    InputBoxSettings m2InputS;
    m2InputS.position = { 205.f, 235.f };
    m2InputS.size = { 70.f, 25.f };
    m2InputS.str = L"7";
    m2InputS.canBeNegative = false;
    m2InputS.maxValue = 9999;
    InputBox m2Input(m2InputS);


    std::wstringstream ss;
    sf::Clock clock;
    bool willCollide = true;
    bool isTouched = false;
    bool isElastic = false;
    bool isStopped = true;
    while (window.isOpen())
    {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        sf::Vector2f mouseUiPosF = window.mapPixelToCoords(mousePos, uiView);


        float deltaTime = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPresed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPresed->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
            // Управление зумом
            if (const auto* scroll = event->getIf<sf::Event::MouseWheelScrolled>()) {
                if (scroll->delta > 0 && currentZoom * 0.9f > Config::MIN_ZOOM) {
                    view.zoom(0.9f);
                    currentZoom *= 0.9f;
                }
                if (scroll->delta < 0 && currentZoom * 1.1f < Config::MAX_ZOOM) {
                    view.zoom(1.1f);
                    currentZoom *= 1.1f;
                }
            }

            elasticMode.handleEvent(*event, mouseUiPosF);

            v1Input.handleEvent(*event, mouseUiPosF);
            v1 = v1Input.getValue();

            m1Input.handleEvent(*event, mouseUiPosF);
            m1 = m1Input.getValue();

            v2Input.handleEvent(*event, mouseUiPosF);
            v2 = v2Input.getValue();

            m2Input.handleEvent(*event, mouseUiPosF);
            m2 = m2Input.getValue();

            if (restartBtn.updateStatus(*event, mouseUiPosF)) {
                    body1.setPositionX(x1);
                    body1.setVelocity(v1);
                    body1.setMass(m1);
                    body2.setMass(m2);
                    body2.setPositionX(x2);
                    body2.setVelocity(v2);
                    initialv1 = v1;
                    initialv2 = v2;
                    isElastic = elasticMode.isChecked();
                    // Неупругое:
                    // m1v1 + m2v2 = v'(m1 + m2)
                    // v' = (m1v1 + m2v2) / (m1 + m2)
                    // Упругое:
                    //v'1 = (v1(m1-m2)-2(m2v2))/(m1+m2)
                    //v'2 = (v2(m2-m1)-2(m1v1))/(m2+m1)
                    v1Prime = !isElastic ? (body1.getMass() * body1.getVelocity() + body2.getMass() * body2.getVelocity()) / (body1.getMass() + body2.getMass()) : 
                        (body1.getVelocity() * (body1.getMass() - body2.getMass()) + 2 * (body2.getMass() * body2.getVelocity())) / (body1.getMass() + body2.getMass());
                    v2Prime = !isElastic ? v1Prime : body1.getVelocity() + v1Prime - body2.getVelocity();
                    isTouched = false;
                    isStopped = false;
                    willCollide = body1.getVelocity() > body2.getVelocity() ? true : false;

                    currentZoom = 1.0f;
                    view = baseView;
            }
            else if (stopBtn.updateStatus(*event, mouseUiPosF)) {
                isStopped = true;
            }
            if (isStopped) {
                body1.setVelocity(0);
                body2.setVelocity(0);
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Left)) view.move({ -cameraSpeed, 0 });
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Right)) view.move({ cameraSpeed, 0 });

        updateBodies(isTouched, body1, body2, deltaTime, isElastic, v1Prime, v2Prime);

        window.clear(Config::BG_COLOR);

        window.setView(uiView);
        window.draw(panel);
        window.draw(restartBtn);
        window.draw(stopBtn);
        window.draw(elasticMode);
        window.draw(v1Input);
        window.draw(m1Input);
        window.draw(v2Input);
        window.draw(m2Input);
        if (!isStopped) {
            
            ss << std::fixed << std::setprecision(2) << L"p\u2081 = " << initialv1 * m1 << L"\n\u03BD\u2081 = " << initialv1 << L"\nm\u2081 = " << body1.getMass();
            drawText(window, text, ss, sf::Vector2f{ static_cast<float>(window.getSize().x) / 3, 25 }, TextAlign::TopLeft);
            ss << std::fixed << std::setprecision(2) << L"p\u2082 = " << initialv2 * m2 << L"\n\u03BD\u2082 = " << initialv2 << L"\nm\u2082 = " << body2.getMass();
            drawText(window, text, ss, sf::Vector2f{ static_cast<float>(window.getSize().x) / 3, 95 }, TextAlign::TopLeft);

            ss << std::fixed << std::setprecision(2) << L"p₁ + p₂ = const\np₁ + p₂ = " << body1.getImpulse() << std::showpos << body2.getImpulse()
                << "=" << std::noshowpos << body1.getImpulse() + body2.getImpulse();
            drawText(window, text, ss, sf::Vector2f{ static_cast<float>(window.getSize().x) / 3, 168 }, TextAlign::TopLeft);
            if (willCollide) {
                ss << std::fixed << std::setprecision(2) << L"p'\u2081 = " << body1.getMass() * v1Prime << L"\n\u03BD'\u2081 = " << v1Prime;
                drawText(window, text, ss, sf::Vector2f{ static_cast<float>(window.getSize().x) / 3 + 150, 25 }, TextAlign::TopLeft);
                ss << std::fixed << std::setprecision(2) << L"p'\u2082 = " << body2.getMass() * v2Prime << L"\n\u03BD'\u2082 = " << v2Prime;
                drawText(window, text, ss, sf::Vector2f{ static_cast<float>(window.getSize().x) / 3 + 150, 95 }, TextAlign::TopLeft);
            }
            else{
                ss << std::fixed << std::setprecision(2) << L"Столкновения не будет";
                drawText(window, text, ss, sf::Vector2f{ static_cast<float>(window.getSize().x) / 3, 220 }, TextAlign::TopLeft);
            }
        }
        ss << L"Столкновение упругое?";
        drawText(window, text, ss, sf::Vector2f{ 5, 25 }, TextAlign::TopLeft);
        ss << L"Ввод:";
        drawText(window, text, ss, sf::Vector2f{ 5, 75 }, TextAlign::TopLeft);
        ss << L"Скорость первого тела:";
        drawText(window, text, ss, sf::Vector2f{ 5, 115 }, TextAlign::TopLeft);
        ss << L"Масса первого тела:";
        drawText(window, text, ss, sf::Vector2f{ 5, 160 }, TextAlign::TopLeft);
        ss << L"Скорость второго тела:";
        drawText(window, text, ss, sf::Vector2f{ 5, 200 }, TextAlign::TopLeft);
        ss << L"Масса второго тела:";
        drawText(window, text, ss, sf::Vector2f{ 5, 240 }, TextAlign::TopLeft);

        ss.unsetf(std::ios_base::floatfield);
        window.setView(view);
        if (!isStopped) {
            ss << std::setprecision(8) << "p = " << body1.getImpulse() << L"\n\u03BD = " << body1.getVelocity() << L"\nm = " << body1.getMass();;
            drawText(window, text, ss, sf::Vector2f{ body1.getPositionX(), Config::BASELINE_Y - Config::BODY_RADIUS - 10.f }, TextAlign::BottomCenter);
            ss << std::setprecision(8) << "p = " << body2.getImpulse() << L"\n\u03BD = " << body2.getVelocity() << L"\nm = " << body2.getMass();
            drawText(window, text, ss, sf::Vector2f{ body2.getPositionX(), Config::BASELINE_Y - Config::BODY_RADIUS - 10.f }, TextAlign::BottomCenter);
        }
        window.draw(groundFill);
        window.draw(line);
        drawSmartHatching(window, view);
        window.draw(body1);
        window.draw(body2);

        text.setCharacterSize(40);
        ss << std::fixed << 1;
        drawText(window, text, ss, sf::Vector2f{ body1.getPositionX(), Config::BASELINE_Y}, TextAlign::MiddleCenter);
        ss << std::fixed << 2;
        drawText(window, text, ss, sf::Vector2f{ body2.getPositionX(), Config::BASELINE_Y }, TextAlign::MiddleCenter);
        text.setCharacterSize(18);

        window.setView(uiView);
        ss << L"ЛКМ - управление\nКолесо - приближение/отдаление\nСтрелки - камера";
        drawText(window, text, ss, sf::Vector2f{ 5.f, static_cast<float>(window.getSize().y - 45.f)}, TextAlign::BottomLeft);
        setDefaultText(text, 25, sf::Color(255, 160, 160));
        ss << L"Esc - Выход";
        drawText(window, text, ss, sf::Vector2f{ 5.f, static_cast<float>(window.getSize().y - 10.f) }, TextAlign::BottomLeft);
        setDefaultText(text, 20, sf::Color::White);
        window.display();
    }
}