/*#include <SFML/Graphics.hpp>

/*
 * Simple SFML 2.1 game taken from a tutorial
 * <http://sfml-dev.org/tutorials/2.1/start-vc.php>
 * This examples draws a circle on the screen
 * Here is the result:
 * <http://sfml-dev.org/tutorials/2.1/images/start-vc-app.png>
 */
/* int main() {
  sf::RenderWindow window(sf::VideoMode(200, 200), "SFML works!");
  sf::CircleShape shape(100.f);
  shape.setFillColor(sf::Color::Green);

  while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) window.close();
    }

    window.clear();
    window.draw(shape);
    window.display();
  }

  return 0;
}*/