#define VARIANT12_TEST
#include "variant12.cpp"
#include <cassert>
#include <climits>

int main(){
    Matrix a=snake(6,5);
    assert(a==Matrix({{10,11,12,13,14},{19,18,17,16,15},
                      {20,21,22,23,24},{29,28,27,26,25},
                      {30,31,32,33,34},{39,38,37,36,35}}));
    Matrix b=rotate90(a);
    assert(b==Matrix({{39,30,29,20,19,10},{38,31,28,21,18,11},
                      {37,32,27,22,17,12},{36,33,26,23,16,13},
                      {35,34,25,24,15,14}}));
    assert(saddles(b)==vector<Point>({{4,5}}));
    replaceNegative(b);
    assert(b==rotate90(a));
    assert(rotate90(rotate90(rotate90(b)))==a);

    assert(snake(0,5).empty() && snake(6,0).empty());
    for(Matrix empty:vector<Matrix>{{},{{}}}){
        assert(rotate90(empty).empty());
        assert(saddles(empty).empty());
        replaceNegative(empty);
    }
    Matrix one={{-7}};
    assert(rotate90(one)==one);
    assert(saddles(one)==vector<Point>({{0,0}}));
    replaceNegative(one);
    assert(one[0][0]==7);
    assert(saddles({{2,2,2},{2,2,2}})==
           vector<Point>({{0,0},{0,1},{0,2},{1,0},{1,1},{1,2}}));
    assert(saddles({{1,2},{2,1}}).empty());
    assert(rotate90({{1,2,3}})==Matrix({{1},{2},{3}}));
    assert(rotate90({{1},{2},{3}})==Matrix({{3,2,1}}));
    Matrix mixed={{-3,0,4,INT_MIN}};
    replaceNegative(mixed);
    assert(mixed==Matrix({{3,0,4,-static_cast<long long>(INT_MIN)}}));
    cout<<"Все тесты пройдены\n";
}
