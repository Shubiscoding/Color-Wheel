#include <SFML/Graphics.hpp>
#include <iostream>
#include <string.h>

struct RectangleBox
{
    sf::RectangleShape shape; 

    RectangleBox(sf::Vector2f Size, sf::Vector2f Position, sf::Color color)
    {
        shape.setSize(Size);
        shape.setPosition(Position);
        shape.setFillColor(color);
    }

    void draw(sf::RenderWindow& window)
    {
        window.draw(shape);
    }

    bool MouseCollide(sf::Vector2f MousePos) const
    {
        return shape.getGlobalBounds().contains(MousePos);
    }

    sf::Vector2f getPosition() const
    {
        return shape.getPosition();
    };

    sf::Vector2f getSize() const
    {
        return shape.getSize();
    }

    void setPosition(sf::Vector2f NewPos)
    {
        shape.setPosition(NewPos);
    }

    void setOutline(float size, sf::Color color)
    {
        shape.setOutlineThickness(size);
        shape.setOutlineColor(color);
    }

};

enum COLOR_ID
{
    RED, GREEN, BLUE, NONE
};

void MovingTheSlider(RectangleBox& bar, RectangleBox& slider, sf::Vector2f& MousePos);
int Normalized(RectangleBox& slider, RectangleBox& bar);

COLOR_ID color_id = NONE; 
const float WIDTH = 800;
const float HEIGHT = 600;

int main() {

    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML 3 Window");
    sf::Style::Default;

    sf::Vector2f BarSize = sf::Vector2f(30.0f, 200.0f);
    sf::Vector2f BoxSize = sf::Vector2f(60.0f, 40.0f);
    sf::Vector2f SliderSize = sf::Vector2f(30.0f, 15.0f);
    float cSize = 17.0f; 
    bool Dragging = false; 
    int r_value = 0; 
    int g_value = 0; 
    int b_value = 0; 

    // Circle
    sf::CircleShape Circle; 
    Circle.setRadius(150.0f);
    Circle.setOrigin(Circle.getGeometricCenter());
    Circle.setPosition(sf::Vector2f((WIDTH / 2.0f) - 200.0f, HEIGHT / 2.0f));
    Circle.setOutlineColor(sf::Color::Color(211, 211, 211, 100));
    Circle.setOutlineThickness(6.0f);

    // Bar
    RectangleBox rBar(BarSize, sf::Vector2f(WIDTH / 2.0f + 50.0f, 200.0f), sf::Color::Red); 
    rBar.setOutline(6.0f, sf::Color::Color(139, 0 , 0, 100));
    RectangleBox gBar(BarSize, sf::Vector2f(WIDTH / 2.0f + 150.0f, 200.0f), sf::Color::Green);
    gBar.setOutline(6.0f, sf::Color::Color(0, 139, 0, 100));
    RectangleBox bBar(BarSize, sf::Vector2f(WIDTH / 2.0f + 250.0f, 200.0f), sf::Color::Blue);
    bBar.setOutline(6.0f, sf::Color::Color(0, 0, 139, 100));
    
    // Slider
    RectangleBox rSlider(SliderSize, sf::Vector2f(rBar.getPosition().x, rBar.getPosition().y), sf::Color::White);
    RectangleBox gSlider(SliderSize, sf::Vector2f(gBar.getPosition().x, gBar.getPosition().y), sf::Color::White);
    RectangleBox bSlider(SliderSize, sf::Vector2f(bBar.getPosition().x, bBar.getPosition().y), sf::Color::White);

    //Value Box 
    RectangleBox box1(BoxSize, sf::Vector2f(rSlider.getPosition().x - 15.0f, 100.0f), sf::Color::White);
    RectangleBox box2(BoxSize, sf::Vector2f(gSlider.getPosition().x - 15.0f, 100.0f), sf::Color::White);
    RectangleBox box3(BoxSize, sf::Vector2f(bSlider.getPosition().x - 15.0f, 100.0f), sf::Color::White);
    box1.setOutline(6.0f, sf::Color::Color(211, 211, 211, 100));
    box2.setOutline(6.0f, sf::Color::Color(211, 211, 211, 100));
    box3.setOutline(6.0f, sf::Color::Color(211, 211, 211, 100));

    //Value Text
    sf::Font font;
    if (!font.openFromFile("fonts\\Pixel Sans Serif.ttf"))
    {
        return -1;
    }
    float Text_y = box1.getPosition().y + 10.0f;

    sf::Text red(font);
    sf::Text blue(font);
    sf::Text green(font);

    red.setCharacterSize(cSize); 
    red.setString("225");
    red.setPosition(sf::Vector2f(box1.getPosition().x + 5.0f, Text_y));
    red.setFillColor(sf::Color::Black);

    green.setCharacterSize(cSize);
    green.setString("225");
    green.setPosition(sf::Vector2f(box2.getPosition().x + 5.0f, Text_y));
    green.setFillColor(sf::Color::Black);

    blue.setCharacterSize(cSize);
    blue.setString("225");
    blue.setPosition(sf::Vector2f(box3.getPosition().x + 5.0f, Text_y));
    blue.setFillColor(sf::Color::Black);

    while (window.isOpen()) 
    {
        //Get the Relative Mouse position
        sf::Vector2i getMousePos = sf::Mouse::getPosition(window);
        sf::Vector2f RelativeMousePos = window.mapPixelToCoords(getMousePos);
        sf::Vector2f NewCords(rSlider.getPosition().x, 0.0f);
        sf::Vector3f ColorCode(0, 0 ,0); 

        //checking for Slider Collision
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
            if (rSlider.MouseCollide(RelativeMousePos))
            {
                color_id = RED;
                Dragging = true;
            }
            else if (gSlider.MouseCollide(RelativeMousePos)) 
            {
                color_id = GREEN;
                Dragging = true;
            }
            else if (bSlider.MouseCollide(RelativeMousePos))
            {
                color_id = BLUE;
                Dragging = true;
            }
        }

        //main loop
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (event->is<sf::Event::MouseButtonReleased>()) {
                Dragging = false;
                color_id = NONE;
            }
        }

        // Actual dragging
        if (Dragging)
        {
            switch (color_id)
            {
            case RED:
                MovingTheSlider(rBar, rSlider, RelativeMousePos);
                r_value = Normalized(rSlider, rBar);
                red.setString(std::to_string(r_value));
                break;
            case GREEN:
                MovingTheSlider(gBar, gSlider, RelativeMousePos);
                g_value = Normalized(gSlider, gBar);
                green.setString(std::to_string(g_value));
                break;
            case BLUE:
                MovingTheSlider(bBar, bSlider, RelativeMousePos);
                b_value = Normalized(bSlider, bBar);
                blue.setString(std::to_string(b_value));
                break;
            case NONE:
                break;
            }

            //setting the color every frame
            Circle.setFillColor(sf::Color::Color(r_value, g_value, b_value, 255));
        };

        window.clear(sf::Color::Color(124, 124, 124, 100));
        //draw it!
        window.draw(Circle);
        rBar.draw(window);
        gBar.draw(window);
        bBar.draw(window);
        rSlider.draw(window);
        gSlider.draw(window);
        bSlider.draw(window);
        box1.draw(window);
        box2.draw(window);
        box3.draw(window);
        window.draw(red);
        window.draw(green);
        window.draw(blue);

        window.display();
    }

    return 0;
}

void MovingTheSlider(RectangleBox& bar, RectangleBox& slider, sf::Vector2f& MousePos) 
{
    sf::Vector2f NewCords(slider.getPosition().x, MousePos.y - slider.getSize().y);
    float BarTop = bar.getPosition().y; 
    float BarBottom = bar.getPosition().y + bar.getSize().y - slider.getSize().y;

    float RMousePos = NewCords.y;

    if ( RMousePos >= BarTop && RMousePos <= BarBottom)
    {
        slider.setPosition(sf::Vector2f(slider.getPosition().x, RMousePos));
    };
}

int Normalized(RectangleBox& slider, RectangleBox& bar)
{
    float BarTop = bar.getPosition().y;
    float BarHeight = bar.getSize().y - slider.getSize().y;
    float slider_y = slider.getPosition().y;
    float Normalized = ( slider_y - BarTop) / BarHeight ;

    return static_cast<int>(Normalized * 255); 
}