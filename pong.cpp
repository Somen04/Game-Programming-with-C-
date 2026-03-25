#include<SFML/Graphics.hpp>
#include "bat.h"
#include<sstream>
//#include "bat.cpp"
int main(){
VideoMode vm(960,540);
RenderWindow window(vm,"Pong");
bat bat(960/2,530-20);
Clock clock;
while(window.isOpen()){
Event event;
while(window.pollEvent(event)){
	if(event.type==event.Closed)
	window.close();
}
if(Keyboard::isKeyPressed(Keyboard::Left)){
	bat.moveLeft();	
}
else{
	bat.stopLeft();
}
if(Keyboard::isKeyPressed(Keyboard::Right)){
	bat.moveRight();	
}
else{
	bat.stopRight();
}
Time dt=clock.restart();
bat.update(dt);

window.clear(Color::Black);
window.draw(bat.getShape());
window.display();
}
}
