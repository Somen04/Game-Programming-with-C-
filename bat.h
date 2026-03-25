#include<SFML/Graphics.hpp>
using namespace sf;
class bat{
private:
Vector2f m_position;
RectangleShape m_shape;
float m_speed=600.0f;
bool m_movingLeft=false;
bool m_movingRight=false;

public:
bat(int st_x,int st_y);
FloatRect getPosition();
RectangleShape getShape();
void moveLeft();
void moveRight();
void stopLeft();
void stopRight();
void update(Time dt);
};
