#include<vector>
#include <iostream>
#include <string>
#include <utility>
#include <queue>
#include <algorithm>
#include <SFML/Graphics.hpp>

using namespace std;
struct Node {
    pair<int,int> position;
    struct Node * parent ;

    Node(int row,int col,Node * parentNode = nullptr){
        position = {row,col};
        parent = parentNode;
    }
};
Node* solveMaze(vector<string>maze){
    int rows = maze.size();
    int cols = maze[0].size();


    std::queue<Node*> q;
     std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));


    Node * start = nullptr;
    pair<int,int >end;
    for(int r =0;r<maze.size();r++){
        for(int c =0;c<maze.size();c++){
            if(maze[r][c] =='S'){
                start = new Node(r,c);
            }
            if(maze[r][c] =='E'){
                end= {r,c};
            }
        }
    }
    if(!start){
        std::cout<<"No starting point"<<endl;
        return nullptr;
    }
        Node* found = nullptr;
    int dr[4] = {-1,1,0,0};
    int dc[4] = {0,0,-1,1};
    q.push(start);
    while(!q.empty()){
        Node * current = q.front();
        q.pop();

        int r =  current->position.first;
        int c =  current->position.second;

        if(std::make_pair(r,c)  == end){
            found = current;
        }
        for(int i =0;i<4;i++){
            int nr = r + dr[i];
            int nc = c + dc[i];
        

        if(nr >= 0 && nr< rows && nc >= 0 && nc <cols && 
        !visited[nr][nc] && maze[nr][nc] !='#'){
            visited[nr][nc] = true ;
            q.push(new Node (nr,nc, current));
            }
         }
    }

    return found;
}
int main() {
    vector<string>maze= {
        "##########",
        "#S.......#",
        "#.######.#",
        "#........#",
        "####.#####",
        "#........#",
        "#.######.#",
        "#......E.#",
        "##########"
    };
    Node* end = solveMaze(maze);
    vector<pair<int,int>> path;
    if(end) {
        Node* cur = end;
        while(cur) {
            path.push_back(cur->position);
            cur = cur->parent;
        }
        reverse(path.begin(), path.end());
    }

    const int CELL_SIZE = 20;
    int width = maze[0].size() * CELL_SIZE;
    int height = maze.size() * CELL_SIZE;
    sf::RenderWindow window(sf::VideoMode(width, height), "Maze Solver");

    vector<sf::RectangleShape> mazeRects;
    for(size_t r = 0; r < maze.size(); r++) {
        for(size_t c = 0; c < maze[r].size(); c++) {
            sf::RectangleShape rect(sf::Vector2f(CELL_SIZE, CELL_SIZE));
            rect.setPosition(c * CELL_SIZE, r * CELL_SIZE);
            if(maze[r][c] == '#') rect.setFillColor(sf::Color::Black);
            else if(maze[r][c] == 'S') rect.setFillColor(sf::Color::Green);
            else if(maze[r][c] == 'E') rect.setFillColor(sf::Color::Red);
            else rect.setFillColor(sf::Color::White);
            mazeRects.push_back(rect);
        }
    }

    vector<sf::RectangleShape> pathRects;
    for(auto& p : path) {
        sf::RectangleShape rect(sf::Vector2f(CELL_SIZE, CELL_SIZE));
        rect.setPosition(p.second * CELL_SIZE, p.first * CELL_SIZE);
        rect.setFillColor(sf::Color::Blue);
        pathRects.push_back(rect);
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        window.clear();
        for(auto& rect : mazeRects) window.draw(rect);
        for(auto& rect : pathRects) window.draw(rect);
        window.display();
    }

    return 0;
}
