#include <fstream>
#include <iostream>
#include <cmath>
#include <limits>
using namespace std;
void calcular_biseccion();
double calcular_punto_medio(double a, double b);
void validar_punto_medio(double *a,double *b,double punto_medio,double f_c, double f_a, double f_b,double *condicion);
void calcular_newton_raphson();
double validar(const string& mensaje, const string& error);


//Función definida que puede ser cambiada a consideración del usuario junto a su derivada
double funcion(double x, double* derivada){
    if (derivada != NULL) {
        *derivada = (3*(x*x)-1);
        // *derivada = -sin(x)-1;
    }
    return x*x*x - x - 2;
    // return cos(x)-x;
}

//Main utilizado como menu pedido por las indicaciones del profesor de este modo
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
        calcular_newton_raphson();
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
//Funcion que calcula las raices de una ecuacion utilizando el metodo de la biseccion
void calcular_biseccion(){
    double a=0,b=0,f_a, f_b, f_c=1,punto_medio,iteraciones=0,condicion=0;
    bool bucle=true;
    a=validar("Ingrese el primer valor de su intervalo: ", "Error: debe ingresar un número.");
    b=validar("Ingrese el segundo valor de su intervalo: ", "Error: debe ingresar un número.");
    while(bucle){
        if (fabs(f_c)<=1e-7){
                cout<<"Convergencia alcanzada"<<endl<<"La raiz es aproximadamente: "<<punto_medio<<endl;
                bucle = false;
                break;}
        else if (iteraciones>50){
                cout<<"Se alcanzo el maximo de iteraciones permitido"<<endl<<"Su raíz mas cercana calculada fue: "<<punto_medio<<endl;
                bucle = false;
                break;}
        else{
            iteraciones ++;
            f_a=funcion(a,0);
            f_b=funcion(b,0);
            punto_medio = calcular_punto_medio(a,b);
            f_c =funcion(punto_medio,0);
            validar_punto_medio(&a,&b,punto_medio,f_c,f_a,f_b,&condicion);
            if (condicion==1){
                cout<<"No se cumple la condición de signo opuesto para el teorema de biseccion \n";
                bucle = false;
                break;
            }
            else if (iteraciones<50 and fabs(f_c)>1e-7){
                cout<<"La iteracion "<<iteraciones<< " obtuvo la raiz " <<punto_medio<<" y el intervalo es ["<<a<<","<<b<<"]"<<endl;}}
}
}
//Funcion que calcula el punto medio entre el intervalo [a,b]
double calcular_punto_medio(double a, double b){
    return (a + b)/2;
}

//Funcion utilizada para validar el punto medio entre el intervalo [a,b], de forma que se cumpla la relacion que da paso al metodo biseccion
void validar_punto_medio(double *a,double *b,double punto_medio,double f_c, double f_a, double f_b, double *condicion){
    if (f_c*f_a<0){
        // cout<<"Es a";
        *b=punto_medio;
    }
    else if (f_c*f_b<0){
        // cout << "Es b";
        *a=punto_medio;

    }
    else {
        *condicion = 1.0;
        
    }
}


//Funcion que calcula las raices utilizando el metodo de Newton-Raphson.
void calcular_newton_raphson(){
    double a=0,f_a=0,iteraciones=0,derivada;
    a=validar("Ingrese la estimacion inicial para Xo ", "Error: debe ingresar un número.");
    bool bucle=true;
    while(bucle){
        f_a=funcion(a,&derivada);
        if (fabs(f_a)<=1e-7){
            cout<<"Convergencia alcanzada"<<endl<<"La raiz es aproximadamente: "<<a<<endl;
            bucle = false;
            break;}
        else{
            iteraciones ++;
            if (derivada == 0){
                cout<<"Error, el valor de su derivada es 0, no se puede ejecutar el método Newton-Raphson."<<endl;
                bucle = false;
                break;
            }
            else{
                a=a-(f_a/derivada);
                cout <<"La iteracion "<<iteraciones<< " obtuvo la raiz "<<a<<endl;}
        }

    }}







//Funcion general de validacion de numeros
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