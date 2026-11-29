#include <SFML/Graphics.hpp>
#include <iostream>

float g = 20.f;
float e = 0.03f;

float base_speed_x = 2000.f;
float base_speed_y = 0.0f;

float normal_base_speed_x = 120.f;
float normal_base_speed_y = 0.0f;

float b_start_x = 100.f;
float b_start_y = 150.f;
float b_wide = 10.f;

float w_x = 450.f;

float normal_dt = 1.f / 60.f;
float fast_dt = 1.f / 240.f;

struct Obj {
  sf::RectangleShape shape;
  float speed_x;
  float speed_y;
  float base_speed_y;
};

// Функция задания новой скорости при столкновении со стеной
void NewV(Obj& obj) { obj.speed_x = -obj.speed_x * e; }

// Функция обновления позиции и скорости объекта за шаг dt
void UpdateObj(Obj& obj, float dt, float total_time, float wall_x) {
  obj.shape.move({obj.speed_x * dt, obj.speed_y * dt});
  obj.speed_y = obj.base_speed_y + g * total_time;

  float obj_wide = obj.shape.getSize().x;
  if (obj.shape.getPosition().x + obj_wide >= wall_x && obj.speed_x > 0) {
    obj.shape.setPosition({wall_x - obj_wide, obj.shape.getPosition().y});
    NewV(obj);
  }
}

int main() {
  // Visual setup
  sf::RenderWindow window(sf::VideoMode({800, 600}), "Task2");

  // 1. Быстрый объект (снаряд, 240 Гц)
  Obj bullet;
  bullet.shape.setSize({b_wide, 10.f});
  bullet.shape.setFillColor(sf::Color::Cyan);
  bullet.shape.setPosition({b_start_x, b_start_y});
  bullet.speed_x = base_speed_x;
  bullet.speed_y = base_speed_y;
  bullet.base_speed_y = base_speed_y;

  // 2. Обычный объект (60 Гц)
  Obj normal_obj;
  normal_obj.shape.setSize({20.f, 20.f});
  normal_obj.shape.setFillColor(sf::Color::Green);
  normal_obj.shape.setPosition({b_start_x, 300.f});
  normal_obj.speed_x = normal_base_speed_x;
  normal_obj.speed_y = normal_base_speed_y;
  normal_obj.base_speed_y = normal_base_speed_y;

  // 3. Неподвижное препятствие (стена)
  sf::RectangleShape rect2({120.f, 600.f});
  rect2.setFillColor(sf::Color::White);
  rect2.setPosition({w_x, 0.0f});

  // Time setup
  sf::Clock base_clock;
  sf::Clock fast_clock;
  sf::Clock global_clock;

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }
    if (fast_clock.getElapsedTime().asSeconds() >= fast_dt) {
      fast_clock.restart();
      float total_time = global_clock.getElapsedTime().asSeconds();

      UpdateObj(bullet, fast_dt, total_time, w_x);

      window.clear(sf::Color::Black);
      window.draw(bullet.shape);
      window.draw(normal_obj.shape);
      window.draw(rect2);
      window.display();
    }
    if (base_clock.getElapsedTime().asSeconds() >= normal_dt) {
      base_clock.restart();
      float total_time = global_clock.getElapsedTime().asSeconds();

      UpdateObj(normal_obj, normal_dt, total_time, w_x);

      window.clear(sf::Color::Black);
      window.draw(bullet.shape);
      window.draw(normal_obj.shape);
      window.draw(rect2);
      window.display();
    }
  }

  return 0;
}
