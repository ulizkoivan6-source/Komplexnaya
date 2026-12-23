#include <iostream>
#include <iomanip>
#include <vector>
#include <utility>
using namespace std;

using Matrix=vector<vector<long long>>;
using Point=pair<int,int>;

Matrix snake(int n,int m){
    if(n<=0 || m<=0) return {};
    Matrix a(n,vector<long long>(m));
    long long value=10;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            // В нечётных строках идём справа налево (индексы с 0).
            int col=(i%2==0)?j:m-1-j;
            a[i][col]=value++;
        }
    }
    return a;
}

void print(const Matrix& a){
    if(a.empty() || a[0].empty()){
        cout<<"Матрица пуста\n";
        return;
    }
    for(const auto& row:a){
        for(long long x:row) cout<<" "<<setw(5)<<x;
        cout<<'\n';
    }
}

Matrix rotate90(const Matrix& a){
    if(a.empty() || a[0].empty()) return {};
    int n=a.size(),m=a[0].size();
    Matrix b(m,vector<long long>(n));
    // Первый столбец становится первой строкой в обратном порядке.
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            b[j][n-1-i]=a[i][j];
    return b;
}

vector<Point> saddles(const Matrix& a){
    vector<Point> points;
    if(a.empty() || a[0].empty()) return points;
    int n=a.size(),m=a[0].size();
    for(int i=0;i<n;i++){
        long long low=a[i][0];
        for(int j=1;j<m;j++)
            if(a[i][j]<low) low=a[i][j];

        // Проверяем все вхождения минимума строки.
        for(int j=0;j<m;j++){
            if(a[i][j]!=low) continue;
            bool ok=true;
            for(int k=0;k<n;k++){
                if(a[k][j]>low){
                    ok=false;
                    break;
                }
            }
            if(ok) points.push_back({i,j});
        }
    }
    return points;
}

// Для исходных чисел типа int модуль помещается в long long.
void replaceNegative(Matrix& a){
    for(auto& row:a)
        for(auto& x:row)
            if(x<0) x=-x;
}

#ifndef VARIANT12_TEST
int main(){
    Matrix a=snake(6,5);
    cout<<"Исходная матрица\n";
    print(a);
    a=rotate90(a);
    cout<<"После поворота на 90 градусов по часовой стрелке\n";
    print(a);

    auto points=saddles(a);
    cout<<"Седловые точки (строка, столбец)\n";
    if(points.empty()) cout<<"Точек нет\n";
    for(auto [i,j]:points)
        cout<<"("<<i+1<<", "<<j+1<<") = "<<a[i][j]<<'\n';
    print(a);

    replaceNegative(a);
    cout<<"После замены отрицательных чисел\n";
    print(a);
    return 0;
}
#endif
