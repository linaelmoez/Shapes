
#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;


class Shape {
protected:
    float x, y;
    sf::Color color;

public:
    Shape(float x, float y, sf::Color color)
        : x(x), y(y), color(color) {
    }

    virtual void draw(sf::RenderWindow& window) = 0;

    virtual ~Shape() {
    }
};


class Point : public Shape {
public:
    Point(float x, float y, sf::Color color)
        : Shape(x, y, color) {
    }

    void draw(sf::RenderWindow& window) override {
        sf::CircleShape point(5);

        point.setPosition(x, y);
        point.setFillColor(color);

        window.draw(point);
    }
};
class Triangle : public Shape {
private:
    float width, height;

public:
    Triangle(float x, float y, float width, float height, sf::Color color)
        : Shape(x, y, color), width(width), height(height) {
    }

    void draw(sf::RenderWindow& window) override {

        sf::ConvexShape triangle;

        triangle.setPointCount(3);

        // First point (top)
        triangle.setPoint(0, sf::Vector2f(width / 2, 0));

        // Second point (bottom left)
        triangle.setPoint(1, sf::Vector2f(0, height));

        // Third point (bottom right)
        triangle.setPoint(2, sf::Vector2f(width, height));

        triangle.setPosition(x, y);

        triangle.setFillColor(sf::Color::Transparent);
        triangle.setOutlineColor(color);
        triangle.setOutlineThickness(2);

        window.draw(triangle);
    }
};

class Line : public Shape {
private:
    float x2, y2;

public:
    Line(float x1, float y1, float x2, float y2, sf::Color color)
        : Shape(x1, y1, color), x2(x2), y2(y2) {
    }

    void draw(sf::RenderWindow& window) override {
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(x, y), color),
            sf::Vertex(sf::Vector2f(x2, y2), color)
        };

        window.draw(line, 2, sf::Lines);
    }
};


class Rect : public Shape {
protected:
    float width, height;

public:
    Rect(float x, float y, float width, float height, sf::Color color)
        : Shape(x, y, color), width(width), height(height) {
    }

    void draw(sf::RenderWindow& window) override {
        sf::RectangleShape rectangle(sf::Vector2f(width, height));

        rectangle.setPosition(x, y);
        rectangle.setFillColor(sf::Color::Transparent);
        rectangle.setOutlineColor(color);
        rectangle.setOutlineThickness(2);

        window.draw(rectangle);
    }
};

class Square : public Rect {
public:
    Square(float x, float y, float side, sf::Color color)
        : Rect(x, y, side, side, color) {
    }

};

class Circle : public Shape {
private:
    float radius;

public:
    Circle(float x, float y, float radius, sf::Color color)
        : Shape(x, y, color), radius(radius) {
    }

    void draw(sf::RenderWindow& window) override {
        sf::CircleShape circle(radius);

        circle.setPosition(x, y);
        circle.setFillColor(sf::Color::Transparent);
        circle.setOutlineColor(color);
        circle.setOutlineThickness(2);

        window.draw(circle);
    }
};


int main() {

    sf::RenderWindow window(
        sf::VideoMode(800, 600),
        "Shapes - Inheritance and Polymorphism"
    );

    // ONE POINTER FROM THE SUPER CLASS
    Shape* ptr = nullptr;

    while (window.isOpen()) {

        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        window.clear(sf::Color::White);

        // 1. POINT
        ptr = new Point(50, 50, sf::Color::Red);
        ptr->draw(window);
        delete ptr;

        // 2. LINE
        ptr = new Line(150, 50, 300, 150, sf::Color::Blue);
        ptr->draw(window);
        delete ptr;

        // 3. RECTANGLE
        ptr = new Rect(350, 50, 150, 100, sf::Color::Green);
        ptr->draw(window);
        delete ptr;

        // 4. CIRCLE
        ptr = new Circle(550, 50, 60, sf::Color::Magenta);
        ptr->draw(window);
        delete ptr;

        // 5. SQUARE
        ptr = new Square(350, 250, 120, sf::Color::Black);
        ptr->draw(window);
        delete ptr;

        // 6. TRIANGLE
        ptr = new Triangle(550, 250, 120, 120, sf::Color::Red);
        ptr->draw(window);
        delete ptr;

        window.display();
    }

    return 0;
}


