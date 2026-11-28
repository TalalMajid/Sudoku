#ifndef SUDOKUGAME_ROUNDEDBUTTON_H
#define SUDOKUGAME_ROUNDEDBUTTON_H

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>

class RoundedButton {
public:
    sf::RectangleShape shape;
    sf::RectangleShape shadow;
    sf::RectangleShape selectionIndicator;
    sf::Text text;
    sf::Color normalColor;
    sf::Color hoverColor;
    sf::Color pressedColor;
    bool isHovered;
    bool isSelected;

    RoundedButton(float x, float y, float width, float height, std::string label, sf::Font& font,
        sf::Color normal = sf::Color(30, 144, 255),
        sf::Color hover = sf::Color(65, 175, 255),
        sf::Color pressed = sf::Color(20, 120, 220)) {

        shape.setSize(sf::Vector2f(width, height));
        shape.setPosition(x, y);
        normalColor = normal;
        hoverColor = hover;
        pressedColor = pressed;
        shape.setFillColor(normalColor);

        shadow.setSize(sf::Vector2f(width, height));
        shadow.setPosition(x + 4, y + 4);
        shadow.setFillColor(sf::Color(0, 0, 0, 80));

        selectionIndicator.setSize(sf::Vector2f(width + 8, height + 8));
        selectionIndicator.setPosition(x - 4, y - 4);
        selectionIndicator.setFillColor(sf::Color::Transparent);
        selectionIndicator.setOutlineThickness(3);
        selectionIndicator.setOutlineColor(sf::Color(255, 192, 203));

        text.setFont(font);
        text.setString(label);
        text.setCharacterSize(16);
        text.setFillColor(sf::Color::White);
        text.setStyle(sf::Text::Bold);

        sf::FloatRect textBounds = text.getLocalBounds();
        text.setPosition(
            x + (width - textBounds.width) / 2 - textBounds.left,
            y + (height - textBounds.height) / 2 - textBounds.top - 2
        );

        isHovered = false;
        isSelected = false;
    }

    void update(sf::Vector2i mousePos, bool mousePressed) {
        isHovered = shape.getGlobalBounds().contains(mousePos.x, mousePos.y);

        if (isHovered && mousePressed) {
            shape.setFillColor(pressedColor);
            shadow.setPosition(shape.getPosition().x + 2, shape.getPosition().y + 2);
        }
        else if (isHovered) {
            shape.setFillColor(hoverColor);
            shadow.setPosition(shape.getPosition().x + 4, shape.getPosition().y + 4);
        }
        else {
            shape.setFillColor(normalColor);
            shadow.setPosition(shape.getPosition().x + 4, shape.getPosition().y + 4);
        }
    }

    bool isClicked(sf::Event& event, sf::RenderWindow& window) {
        if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            return shape.getGlobalBounds().contains(mousePos.x, mousePos.y);
        }
        return false;
    }

    void setSelected(bool selected) {
        isSelected = selected;
    }

    void draw(sf::RenderWindow& window) {
        if (isSelected) {
            window.draw(selectionIndicator);
        }
        window.draw(shadow);
        window.draw(shape);
        window.draw(text);
    }
};

#endif //SUDOKUGAME_ROUNDEDBUTTON_H