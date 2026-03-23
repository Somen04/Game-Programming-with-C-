#include<SFML/Graphics.hpp>
#include<iostream>
#include<ctime>
#include<cstdlib>
#include<sstream>
#include<cstring>
using namespace sf;
using namespace std;

const int num_branches=6;
Sprite branches[num_branches];
enum class side{LEFT,RIGHT,NONE};
side branchPosition[num_branches];

void updateBranches(int seed){
    for(int j=num_branches-1; j>0;j--){
    branchPosition[j] = branchPosition[j-1];
    }
    srand((int)time(0)+seed);
    int r=(rand()%5);
    switch(r){
    case 0:
    branchPosition[0]=side::LEFT;
    break;
    case 1:
    branchPosition[0]=side::RIGHT;
    break;
    default:
    branchPosition[0]=side::NONE;
    break;
    }
}

int main(){

VideoMode vm(1600,900);
RenderWindow window(vm,"Timber");
//View view (FloatRect(0,0,1600,900));
//window.setView(view);

Texture textureBackground;
textureBackground.loadFromFile("graphics/background.png");
Sprite spriteBackground;
spriteBackground.setTexture(textureBackground);
spriteBackground.setPosition(0,0);

Texture textureTree;
textureTree.loadFromFile("graphics/tree.png");
Sprite spriteTree;
spriteTree.setTexture(textureTree);
spriteTree.setPosition(650,-200);
spriteTree.setScale(0.5f,1.0f);

Texture textureCloud;
textureCloud.loadFromFile("graphics/cloud.png");
Sprite spc1;
Sprite spc2;
Sprite spc3;
spc1.setTexture(textureCloud);
spc2.setTexture(textureCloud);
spc3.setTexture(textureCloud);
spc1.setPosition(0,0);
spc2.setPosition(0,210);
spc3.setPosition(0,310);
spc1.setScale(0.5f,0.5f);
spc2.setScale(0.5f,0.5f);
spc3.setScale(0.5f,0.5f);

Texture textureBee;
textureBee.loadFromFile("graphics/bee.png");
Sprite spriteBee;
spriteBee.setTexture(textureBee);
spriteBee.setPosition(540,240);
spriteBee.setScale(0.5f,0.5f);



Texture textureBranch;
textureBranch.loadFromFile("graphics/branch.png");
for(int i=0;i<num_branches;i++){
branches[i].setTexture(textureBranch);
branches[i].setPosition(-2000,-2000);
branches[i].setOrigin(220,20);
}


bool beeActive=false;
float beeSpeed=0.0f;
bool cloudActive1=false;
float cloudSpeed1=0.1f;
bool cloudActive2=false;
float cloudSpeed2=0.1f;
bool cloudActive3=false;
float cloudSpeed3=0.1f;
bool paused=true;
Time dt;
Clock clock;

Text text;
Font font;
font.loadFromFile("fonts/KOMIKAP_.ttf");
text.setString("Press Enter to Start");
text.setFont(font);
text.setCharacterSize(60);
text.setFillColor(Color::Red);
text.setPosition(1700/2.0f,900/2.0f);

Text score;
score.setString("SCORE:");
score.setFont(font);
score.setCharacterSize(30);
score.setFillColor(Color::Red);
score.setPosition(60,60);

FloatRect textRect=text.getLocalBounds();
text.setOrigin(textRect.left+textRect.width/2.0f,textRect.top+textRect.height/2.0f);

FloatRect textRect1=score.getLocalBounds();
score.setOrigin(textRect1.left+textRect1.width/2.0f,textRect1.top+textRect1.height/2.0f);
int scoreint;

RectangleShape timebar;
float timebarstartwidth=400;
float timebarheight=50;
timebar.setSize(Vector2f(timebarstartwidth,timebarheight));
timebar.setPosition(580.f,750.f);
timebar.setFillColor(Color::Red);
timebar.setOutlineColor(Color::Black);
timebar.setOutlineThickness(5.f);

Time gameTimeTotal;
float timeremaining=6.f;
float timebarwidthpersecond=timebarstartwidth/timeremaining;

Texture textureRIP;
textureRIP.loadFromFile("graphics/rip.png");
Sprite spriteRIP;
spriteRIP.setTexture(textureRIP);
spriteRIP.setPosition(820,550);

Texture texturePlayer;
texturePlayer.loadFromFile("graphics/player.png");
Sprite spritePlayer;
spritePlayer.setTexture(texturePlayer);
spritePlayer.setPosition(820,550);
spritePlayer.setScale(0.75f,0.75f);
side PlayerSide=side::LEFT;

Texture textureAxe;
textureAxe.loadFromFile("graphics/axe.png");
Sprite spriteAxe;
spriteAxe.setTexture(textureAxe);
spriteAxe.setPosition(790,630);
spriteAxe.setScale(0.75f,0.75f);

const float AXE_POSITION_LEFT=700;
const float AXE_POSITION_RIGHT=1075;

Texture textureLog;
textureLog.loadFromFile("graphics/log.png");
Sprite spriteLog;
spriteLog.setTexture(textureLog);
spriteLog.setPosition(790,630);
//spriteLog.setScale(0.75f,0.75f);

bool logActive=false;
float logSpeedx=1000;
float logSpeedy=-1500;
bool acceptInput;
while(window.isOpen()){
	dt=clock.restart();
	
	for(int i=0;i<num_branches;i++){
	float height=i*110;
	if(branchPosition[i]==side::LEFT)
	{
	branches[i].setPosition(430,height);
	branches[i].setRotation(180);
	}
	else if(branchPosition[i]==side::RIGHT){
	branches[i].setPosition(1020,height);
	branches[i].setRotation(0);
	}
	else
	branches[i].setPosition(3000,height);
	}
	
	if(Keyboard::isKeyPressed(Keyboard::Return))
	{
	paused=false;
	spriteRIP.setPosition(820,2000);
	spritePlayer.setPosition(820,550);
	acceptInput=true;
	}
	
	if(acceptInput){
	if(Keyboard::isKeyPressed(Keyboard::Right)){
	PlayerSide=side::RIGHT;
	scoreint++;
	timeremaining+=(2/scoreint)+0.15;
	spriteAxe.setPosition(AXE_POSITION_RIGHT,spriteAxe.getPosition().y);
	spritePlayer.setPosition(1200,720);
	updateBranches(scoreint);
	spriteLog.setPosition(810,720);
	logSpeedx=-5000;
	logActive=true;
	acceptInput=false;
	//chop.play();
	}
	if(Keyboard::isKeyPressed(Keyboard::Left)){
	PlayerSide=side::LEFT;
	scoreint++;
	timeremaining+=(2/scoreint)+0.15;
	spriteAxe.setPosition(AXE_POSITION_LEFT,spriteAxe.getPosition().y);
	spritePlayer.setPosition(580,720);
	updateBranches(scoreint);
	spriteLog.setPosition(810,720);
	logSpeedx=5000;
	logActive=true;
	acceptInput=false;
	//chop.play();
	}
	}
	if(!paused){
	if(Keyboard::isKeyPressed(Keyboard::Left))
	scoreint++;
	std::stringstream ss;
	ss<<"SCORE:"<<scoreint;
	score.setString(ss.str());
	
	updateBranches(1);
        updateBranches(2);
        updateBranches(3);
        updateBranches(4);
        updateBranches(5);
        
	timeremaining-=dt.asSeconds();
	timebar.setSize(Vector2f(timebarwidthpersecond*timeremaining,timebarheight));
	if(timeremaining<=0.0f){
	paused=true;
	text.setString("Out Of Time");
	}
	
	//bee
	if(!beeActive){
	srand((int)time(0));
	beeSpeed=(rand()%200)+200;
	
	srand((int)time(0)*10);
	float height=(rand()%350)+550;
	spriteBee.setPosition(1630,height);
	beeActive=true;
	}
	else{
	spriteBee.setPosition(
	spriteBee.getPosition().x-(beeSpeed*dt.asSeconds()*0.5f),
	spriteBee.getPosition().y);
	if(spriteBee.getPosition().x<-100)
	beeActive=false;
	}
	//c1
	if(!cloudActive1){
	srand((int)time(0));
	cloudSpeed1=(rand()%200)+200;
	
	srand((int)time(0)*5);
	spc1.setPosition(1610,240);
	cloudActive1=true;
	}
	else{
	spc1.setPosition(
	spc1.getPosition().x-(cloudSpeed1*dt.asSeconds()*0.25f),
	spc1.getPosition().y);
	if(spc1.getPosition().x<-200)
	cloudActive1=false;
	}
	//c2
	if(!cloudActive2){
	srand((int)time(0));
	cloudSpeed2=(rand()%200)+200;
	
	srand((int)time(0)*5);
	spc2.setPosition(1610,0);
	cloudActive2=true;
	}
	else{
	spc2.setPosition(
	spc2.getPosition().x-(cloudSpeed2*dt.asSeconds()*0.5f),
	spc2.getPosition().y);
	if(spc2.getPosition().x<-200)
	cloudActive2=false;
	}
	//c3
	if(!cloudActive3){
	srand((int)time(0));
	cloudSpeed3=(rand()%200)+200;
	
	srand((int)time(0)*5);
	spc3.setPosition(1610,90);
	cloudActive3=true;
	}
	else{
	spc3.setPosition(
	spc3.getPosition().x-(cloudSpeed3*dt.asSeconds()*0.1f),
	spc3.getPosition().y);
	if(spc3.getPosition().x<-200)
	cloudActive3=false;
	}
	}
	
	
	Event event;
	while (window.pollEvent(event)){
	if(event.type==event.Closed)
	window.close();
	}
	if(Keyboard::isKeyPressed(Keyboard::Escape))
	{
	window.close();
	}
	Event event1;
	while (window.pollEvent(event)){
	if(event.type==Event::KeyReleased && !paused){
	acceptInput=true;
	spriteAxe.setPosition(2000,spriteAxe.getPosition().y);
	}
	}
        
        
        
window.clear(Color::Cyan);
window.draw(spriteBackground);
window.draw(spc1);
window.draw(spc2);
window.draw(spc3);
window.draw(spriteTree);
window.draw(spriteBee);
window.draw(spriteRIP);
window.draw(spritePlayer);
window.draw(spriteAxe);
for(int i=0;i<num_branches;i++){
window.draw(branches[i]);
}

window.draw(timebar);

if(paused){
window.draw(text);
}
window.draw(score);
window.display();
}

return 0;
}


