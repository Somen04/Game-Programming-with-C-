#include "bat.h" 

bat::bat(int st_x,int st_y){
	m_position.x=st_x;
	m_position.y=st_y;
	m_shape.setSize(Vector2f(50,5));
	m_shape.setPosition(m_position);
}
FloatRect bat::getPosition(){
	return m_shape.getGlobalBounds();
}

RectangleShape bat::getShape(){
	return m_shape;
}
void bat::moveLeft(){
	m_movingLeft=true;
}
void bat::moveRight(){
	m_movingRight=true;
}
void bat::stopLeft(){
	m_movingLeft=false;
}
void bat::stopRight(){
	m_movingRight=false;
}
void bat::update(Time dt){
	if(m_movingLeft)
		if(m_position.x>0)
			m_position.x-=m_speed*dt.asSeconds();

	if(m_movingRight)
		if(m_position.x<910)
			m_position.x+=m_speed*dt.asSeconds();
	m_shape.setPosition(m_position);
}
