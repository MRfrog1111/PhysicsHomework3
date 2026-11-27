#include <SFML/Graphics.hpp>

float base_speed_x = 1.f;
float base_speed_y = 0.0f;

float b_start_x = 100.f;
float b_start_y = 150.f;

float w_x = 450.f;
int main() {
    //visual setup
  sf::RenderWindow window(sf::VideoMode({800, 600}), "Task1");
  sf::RectangleShape bullet({10.f, 10.f});  
  bullet.setFillColor(sf::Color::Cyan);       
  bullet.setPosition({b_start_x, b_start_y});  
  sf::RectangleShape rect2({120.f, 600.f});  
  rect2.setFillColor(sf::Color::White);   
  rect2.setPosition({w_x, 0.0f});            

  //time setup
  sf::Clock clock;
  window.setFramerateLimit(60);
  float dt = 1 / 60;
  float fps = 1.f / dt;

  float speed_x = base_speed_x;
  float speed_y = base_speed_y;

  // Главный цикл приложения
  while (window.isOpen()) {
    // Обработка событий в стиле SFML 3
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }

    if (clock.getElapsedTime().asSeconds() >= dt) {
      bullet.move(sf::Vector2f(speed_x, speed_y));

      // Очистка экрана черным цветом
      window.clear(sf::Color::Black);

      // Отрисовка обоих прямоугольников
      window.draw(bullet);
      window.draw(rect2);

      // Отображение кадра на экране
      window.display();
    }
  }

  return 0;
}
