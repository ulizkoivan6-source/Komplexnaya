#define VARIANT12_TEST
#include "variant12.cpp"
#include <cassert>
#include <climits>

#include <sstream>
#include <string>

using namespace std;

// Вместо клавиатуры подаём строку в тот же поток, который читает snake.
Matrix readMatrix(int n,int m,const string& data){
    istringstream input(data);
    auto* previous=cin.rdbuf(input.rdbuf());
    Matrix result=snake(n,m);
    cin.rdbuf(previous);
    return result;
}

int main(){
    // Оба примера из раздела 6 отчёта.
    const string rest=" 0 4 7 3 8 -5 1 12 14 6 2 -3 9 5 0 7 4 11 16 -8 3 6 2 1 9 -4 5 13";
    Matrix first=readMatrix(6,5,"-2"+rest);
    assert(first==Matrix({{10,-2,0,4,7},{12,1,-5,8,3},{14,6,2,-3,9},
                          {11,4,7,0,5},{16,-8,3,6,2},{13,5,-4,9,1}}));
    Matrix rotated=rotate90(first);
    assert(findSaddlePoints(rotated)==vector<Point>({{0,5}}));
    absMatr(rotated);
    assert(rotated==Matrix({{13,16,11,14,12,10},{5,8,4,6,1,2},{4,3,7,2,5,0},
                            {9,6,0,3,8,4},{1,2,5,9,3,7}}));
    Matrix second=readMatrix(6,5,"17"+rest);
    assert(!second.empty() && findSaddlePoints(rotate90(second)).empty());

    assert(readMatrix(1,1,"")==Matrix{{10}});
    assert(readMatrix(2,2,"1 2").empty());
    assert(readMatrix(1,2,"abc").empty());
    assert(readMatrix(1,2,"2.5").empty());
    assert(readMatrix(1,2,"2147483648").empty());
    assert(readMatrix(-1,5,"").empty());

    // Прежний пример с последовательными числами тоже задаём через ввод.
    Matrix a=readMatrix(6,5,"11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39");
    assert(a==Matrix({{10,11,12,13,14},{19,18,17,16,15},
                      {20,21,22,23,24},{29,28,27,26,25},
                      {30,31,32,33,34},{39,38,37,36,35}}));
    Matrix b=rotate90(a);
    assert(b==Matrix({{39,30,29,20,19,10},{38,31,28,21,18,11},
                      {37,32,27,22,17,12},{36,33,26,23,16,13},
                      {35,34,25,24,15,14}}));
    assert(findSaddlePoints(b)==vector<Point>({{4,5}}));
    absMatr(b);
    assert(b==rotate90(a));
    assert(rotate90(rotate90(rotate90(b)))==a);

    assert(snake(0,5).empty() && snake(6,0).empty());
    for(Matrix empty:vector<Matrix>{{},{{}}}){
        assert(rotate90(empty).empty());
        assert(findSaddlePoints(empty).empty());
        absMatr(empty);
    }
    Matrix one={{-7}};
    assert(rotate90(one)==one);
    assert(findSaddlePoints(one)==vector<Point>({{0,0}}));
    absMatr(one);
    assert(one[0][0]==7);
    assert(findSaddlePoints({{2,2,2},{2,2,2}})==
           vector<Point>({{0,0},{0,1},{0,2},{1,0},{1,1},{1,2}}));
    assert(findSaddlePoints({{1,2},{2,1}}).empty());
    assert(rotate90({{1,2,3}})==Matrix({{1},{2},{3}}));
    assert(rotate90({{1},{2},{3}})==Matrix({{3,2,1}}));
    Matrix mixed={{-3,0,4,INT_MIN}};
    absMatr(mixed);
    assert(mixed==Matrix({{3,0,4,-static_cast<long long>(INT_MIN)}}));
    cout<<"Все тесты пройдены\n";
}
