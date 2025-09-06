#include <fstream>
#include <iostream>
#include <cmath>
#include <limits>
using namespace std;
void calcular_biseccion();
double calcular_punto_medio(double a, double b);
void validar_punto_medio(double *a,double *b,double punto_medio,double f_c, double f_a, double f_b,double *iteraciones);
double validar(const string& mensaje, const string& error);

double funcion_biseccion(double x){
    return x*x*x - x - 2;
}

int main(){
    cout << "***Calculadora de Raices Numericas***"<<endl;
    cout << "Seleccione el metodo:"<<endl<<"1. Metodo de Biseccion"<<endl<<"2. Metodo de Newton-Raphson"<<endl<<"3. Salir"<<endl;
    bool bucle =true;
    int eleccion;
    while (bucle){
    eleccion= validar("Opcion: ", "Error: debe ingresar un número.");
    switch (eleccion)
    {
    case 1:
        calcular_biseccion();
        break;
    case 2:
        break;
    case 3:
        bucle =false;
        cout<<"Hasta pronto";
        break;
    default:
        cout <<"Ingrese solo una de las dos opciones mostradas"<<endl;
        break;
    }}



    return 0;


}

void calcular_biseccion(){
    double a=0;
    double b=0;
    double f_a;
    double f_b;
    double f_c=1;
    double punto_medio;
    double parar = 0.0000001;
    double iteraciones=0;
    bool bucle=true;
    a=validar("Ingrese el primer valor de su intervalo: ", "Error: debe ingresar un número.");
    b=validar("Ingrese el segundo valor de su intervalo: ", "Error: debe ingresar un número.");
    while(bucle){
        if (fabs(f_c)<=1e-7 || iteraciones>=100){
            bucle = false;
            break;
        }
        else{
            iteraciones ++;
            f_a=funcion_biseccion(a);
            f_b=funcion_biseccion(b);
            punto_medio = calcular_punto_medio(a,b);
            f_c =funcion_biseccion(punto_medio);
            validar_punto_medio(&a,&b,punto_medio,f_c,f_a,f_b,&iteraciones);
            if (iteraciones<100 and fabs(f_c)>1e-7){
                cout << f_c<<endl;
            }
            else{}}
}
}
double calcular_punto_medio(double a, double b){
    return (a + b)/2;
}

void validar_punto_medio(double *a,double *b,double punto_medio,double f_c, double f_a, double f_b, double *iteraciones){
    if (f_c*f_a<0){
        // cout<<"Es a";
        *b=punto_medio;
    }
    else if (f_c*f_b<0){
        // cout << "Es b";
        *a=punto_medio;

    }
    else {
        cout<<"No se cumple la condición de signo opuesto para el teorema de biseccion \n";
        *iteraciones = 100;
        
    }
}

double validar(const string& mensaje, const string& error) {
    double valor;
    bool valor_bueno = false;

    while (!valor_bueno) {
        cout << mensaje;
        cin >> valor;

        if (cin.fail()) {
            cout << error << endl;
            cin.clear(); // limpiar el estado de error
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // descartar lo malo
        } else {
            valor_bueno = true;
        }
    }

    return valor;
}