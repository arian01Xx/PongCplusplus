#include <termios.h> //para el presionado de teclas y movimientos

#include <unistd.h> //para sleep() y usleep()
#include <cstdlib> //para system("clear") y rand()
#include <fcntl.h>

#include <algorithm>
#include <iostream>
#include <thread>
#include <string>
#include <vector>

//COLORES
//colorear texto 3x y fondo 4x
#define ROJO        "\033[31m" //-> en el futuro usar constexpr const char* ROJO ="\033[31m";
#define VERDE       "\033[32m"
#define AMARILLO    "\033[33m"
#define AZUL        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define BLANCO      "\033[37m"
#define RESET       "\033[0m"

//OBJETOS
#define BALL  "\u2b24"
#define BLOCK "\u2588"
#define EMPTY " "

constexpr int MAX_ANGLE=3;
constexpr const char* CLEAR = "\033[2J\033[H";

//////////////////////////////////ZONA INPUT PARA EL USER
struct termios orig_termios;

void enableRawMode(){
    tcgetattr(STDIN_FILENO, &orig_termios);

    struct termios raw=orig_termios;
    raw.c_lflag &=~(ICANON | ECHO);

    raw.c_cc[VMIN]=0;
    raw.c_cc[VTIME]=0;

    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
}

void disableRawMode(){
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}

struct World{
    int startX_player1, startX_player2;
    int score1=0, score2=0;

    std::vector<std::vector<int>> world={
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    std::vector<std::vector<int>> copy_world=world;

    int row=world.size();
    int col=world[0].size();

    void print(){
        for(int i=0; i<row; i++){
            for(int j=0; j<col; j++){
                if(copy_world[i][j]==0) std::cout<<EMPTY;
                else if(copy_world[i][j]==1) std::cout<<AZUL<<BLOCK<<RESET;
                else if(copy_world[i][j]==2) std::cout<<CYAN<<BLOCK<<RESET;
                else if(copy_world[i][j]==3) std::cout<<VERDE<<BALL<<RESET;
                else if(copy_world[i][j]==4) std::cout<<ROJO<<BLOCK<<RESET;
            }
            std::cout<<std::endl;
        }
    }

    char readKey(){
        char c;
        int n=read(STDIN_FILENO, &c, 1);
        if(n==1) return c;
        return 0;
    }
};

struct Points{
    std::vector<std::vector<int>> one{
        {4,4,0},
        {0,4,0},
        {0,4,0},
        {0,4,0},
        {4,4,4}
    };

    std::vector<std::vector<int>> two{
        {4,4,4},
        {0,0,4},
        {4,4,4},
        {4,0,0},
        {4,4,4}
    };

    std::vector<std::vector<int>> three{
        {4,4,4},
        {0,0,4},
        {4,4,4},
        {0,0,4},
        {4,4,4}
    };

    std::vector<std::vector<int>> four{
        {4,0,4},
        {4,0,4},
        {4,4,4},
        {0,0,4},
        {0,0,4}
    };

    std::vector<std::vector<int>> five{
        {4,4,4},
        {4,0,0},
        {4,4,4},
        {0,0,4},
        {4,4,4}
    };

    std::vector<std::vector<int>> six{
        {4,4,4},
        {4,0,0},
        {4,4,4},
        {4,0,4},
        {4,4,4}
    };

    std::vector<std::vector<int>> seven{
        {4,4,4},
        {0,0,4},
        {0,0,4},
        {0,0,4},
        {0,0,4}
    };

    std::vector<std::vector<int>> eight{
        {4,4,4},
        {4,0,4},
        {4,4,4},
        {4,0,4},
        {4,4,4}
    };

    std::vector<std::vector<int>> nine{
       {4,4,4},
       {4,0,4},
       {4,4,4},
       {0,0,4},
       {4,4,4} 
    };

    std::vector<std::vector<int>> ten{
        {4,4,0,0,4,4,4},
        {0,4,0,0,4,0,4},
        {0,4,0,0,4,0,4},
        {0,4,0,0,4,0,4},
        {4,4,4,0,4,4,4}
    };

    void update(World& world){
        if(world.score1==1) drawingRight(world, one);
        else if(world.score1==2) drawingRight(world, two);
        else if(world.score1==3) drawingRight(world, three);
        else if(world.score1==4) drawingRight(world, four);
        else if(world.score1==5) drawingRight(world, five);
        else if(world.score1==6) drawingRight(world, six);
        else if(world.score1==7) drawingRight(world, seven);
        else if(world.score1==8) drawingRight(world, eight);
        else if(world.score1==9) drawingRight(world, nine);
        else if(world.score1==10){
            drawingRight(world, ten);
            world.score1=0;
        }

        if(world.score2==1) drawingLeft(world, one);
        else if(world.score2==2) drawingLeft(world, two);
        else if(world.score2==3) drawingLeft(world, three);
        else if(world.score2==4) drawingLeft(world, four);
        else if(world.score2==5) drawingLeft(world, five);
        else if(world.score2==6) drawingLeft(world, six);
        else if(world.score2==7) drawingLeft(world, seven);
        else if(world.score2==8) drawingLeft(world, eight);
        else if(world.score2==9) drawingLeft(world, nine);
        else if(world.score2==10){
            drawingLeft(world, ten);
            world.score2=0;
        }
    }

    void drawingLeft(World& _world, std::vector<std::vector<int>> number){
        for(int i=0; i<number.size(); i++){
            for(int j=0; j<number[0].size(); j++){
                if(number[i][j]==4) _world.copy_world[1+i][14+j]=4;
            }
        }
    }

    void drawingRight(World& _world, std::vector<std::vector<int>> number){
        for(int i=0; i<number.size(); i++){
            for(int j=0; j<number[0].size(); j++){
                if(number[i][j]==4) _world.copy_world[1+i][45+j]=4;
            }
        }
    }
};

struct Input{
    bool keys[256]={false};
};

struct Player1{ 
    int y=2;
    int start_x;
    int paddle_height=3;

    /*enum Dir{ //enum dir es para que se mueva en automatico asi como el tetris
        UP,
        DOWN
    };*/
    
    //Dir dir=UP;

    void init(World& _world, int pos){
        y=pos;
        start_x=(_world.row/2)-(paddle_height/2); 
        //draw(_world, pos);
    }

    void draw(World& world){
        //DIBUJO del bloque manipulable para player 1 y 2
        for(int x=0; x<paddle_height; x++){ 
            world.copy_world[start_x+x][y]=2;
        }
    }

    virtual void handleInput(const Input& input, World& _world){
        /*if(k=='w') dir=UP; //esto se activa si queremos usar enum Dir para movimiento
         *                      automatico
        if(k=='s') dir=DOWN;*/

        if(input.keys['w']) start_x--;
        if(input.keys['s']) start_x++;

        if(start_x<1) start_x=1;

        if(start_x + paddle_height>=_world.row-1) start_x=_world.row-1 - paddle_height;
    }

    virtual void update(World& _world, bool& game){
        //el game sera false bajo cierta condicion de parada
        //cuando llegue a cierto puntaje
        _world.startX_player1=start_x;
        draw(_world);
    }
};

struct Player2: Player1{
    void handleInput(const Input& input, World& _world) override{
        /*if(k=='w') dir=UP; //esto se activa si queremos usar enum Dir para movimiento
         *                      automatico
        if(k=='s') dir=DOWN;*/

        if(input.keys['i']) start_x--;
        if(input.keys['k']) start_x++;

        if(start_x<1) start_x=1;

        if(start_x + paddle_height>=_world.row-1) start_x=_world.row-1 - paddle_height;
    }

    void update(World& _world, bool& game) override{
        _world.startX_player2=start_x;
        draw(_world);
    }
};

struct Ball{
    int ball=3;
    int x, y;
    int dx=1, dy=1;
    std::vector<int> player1, player2;

    void init(World& _world){
        x=_world.row/2;
        y=_world.col/2;

        draw(_world);
    }

    void recognized(World& world){
        player1.clear();
        player2.clear();

        for(int i=0; i<3; i++){
            player1.push_back(world.startX_player1 + i);
            player2.push_back(world.startX_player2 + i);
        }
    }

    void draw(World& _world){
        _world.copy_world[x][y]=ball;
    }

    bool verify(int coord, const std::vector<int>& player){
        return std::find(player.begin(), player.end(), coord) != player.end();
    }

    void update(World& world){
        recognized(world);

        //AVANZA HACIA LA DERECHA
        if(y+dy<1){
            dy=1; //chocò la pared izquierda y avanza hacia la derecha
            world.score1++;
        }
        if(y+dy==2 && verify(x+dx, player1)){
            dy=1; //paddle, rebote horizontal      
            int center=player1[player1.size()/2];
            dx=std::clamp((x+dx)-center, -1, 1); //ahora solo tiene tres estados
                                                 //-1 sube, 0 recto, +1 baja
            dx=std::clamp(dx, -MAX_ANGLE, MAX_ANGLE);
        }

        //RETROCEDE HACIA LA IZQUIERDA
        if(y+dy>world.col-2){
            dy=-1; //choca la pared derecha y avanza hacia la izquierda
            world.score2++;
        }
        if(y+dy==world.col-3 && verify(x+dx, player2)){
            dy=-1; //paddle, rebote derecha
            int center=player2[player2.size()/2];
            dx=std::clamp((x+dx)-center,-1,1);
            dx=std::clamp(dx, -MAX_ANGLE, MAX_ANGLE);   
        }

        //BAJA Y SUBE
        if(x+dx<1) dx=1;
        if(x+dx>world.row-2) dx=-1;

        x+=dx;
        y+=dy;
        
        draw(world);
    }
};

void execute(){
    World _world;
    Points _points;
    Ball _ball;
    Input _input;

    Player1* _player1=new Player1;
    Player2* _player2=new Player2;

    _ball.init(_world);
    _player1->init(_world, 2);
    _player2->init(_world, _world.col-3);

    bool game=true;

    while(game){
        for(bool& k: _input.keys) k=false; //hace limpieza de trues para que no se quede
                                           //en ese estado

        char k1=_world.readKey();
        if(k1!=0) _input.keys[(unsigned char)k1]=true;
        
        std::cout<<CLEAR;
        _world.copy_world=_world.world; //limpiar frame
        
        //ACTUALIZACION DE ESTADO EN LA COPIA
        _player1->handleInput(_input, _world); //si es uno usarà las teclas -> 'w' y 's'
        _player1->update(_world, game); //solo se modifica la copia

        _player2->handleInput(_input, _world); //si es dos usarà flecha arriba y flecha abajo
        _player2->update(_world, game);

        _points.update(_world); //aqui tambien dibuja el puntaje de los oponentes

        _ball.update(_world);
        _world.print();
        usleep(50000);
    }

    std::cout<<CLEAR;
}

int main(){

    enableRawMode();
    execute();
    disableRawMode();

    return 0;
}
