
#ifndef __LISTA_H__
#define __LISTA_H__

#include <iostream>
using namespace std;
template <typename T>
class Lista {
    public:
    Lista();
    ~Lista();


    int longitud();


    void agregarAtras(const T elemento);

    // Pre: 0 <= posicion < longitud()
    T iesimo(const int posicion);

    void borrarUltimo();

    // Pre: 0 <= posicion < longitud()
    void borrarIesimo(const int posicion);

    T cursor();

    void avanzar();

    void retroceder();

    private:
        struct nodo {
            nodo(T un_elemento) : elemento(un_elemento), siguiente(nullptr), anterior(nullptr) {}
            T elemento;
            nodo* siguiente;
            nodo* anterior;
        };

        nodo* _primero;
        nodo* _cursor;
        int _longitud;
};

template <typename T>
Lista<T>::Lista() : _primero(nullptr), _cursor(nullptr),_longitud(0) {}

template <typename T>
int Lista<T>::longitud() {
    return _longitud;
}
template <typename T>
void Lista<T>::agregarAtras(const T elemento) {
    nodo* nuevo = new nodo(elemento);

    if (_primero == nullptr) {
          _primero = nuevo;
          _cursor= nuevo;
    } else {
        // avanzo hasta que `actual` sea el último nodo
        nodo* actual = _primero;
        while (actual->siguiente != nullptr) {
            actual = actual->siguiente;
        }

        nuevo->anterior = actual;
        actual->siguiente = nuevo;
    }
    _longitud++;
}
template <typename T>
T Lista<T>::iesimo(const int posicion) {
    // avanzo hasta que `actual` sea el iésimo nodo
    nodo* actual = _primero;
    int i = 0;
    while (i < posicion){
        actual = actual->siguiente;
        i++;
    }

    return actual->elemento;
}
template <typename T>
Lista<T>::~Lista() {
    nodo * actual = _primero;
    while (actual != nullptr) {
        nodo* sig = actual->siguiente;
        delete actual;
        actual = sig;
    }
    _primero = nullptr;
    
    _cursor = nullptr;
}

template <typename T>
void Lista<T>::borrarIesimo(const int posicion){
    if(posicion==0){
        nodo* borrar= _primero;

        if(_cursor == borrar){
            if(borrar->siguiente != nullptr){
                _cursor=borrar->siguiente;
            } else{
                _cursor=nullptr;    
            }
        }

        _primero=_primero->siguiente;
        if(_primero != nullptr){
            _primero->anterior = nullptr;
        }
        delete borrar;
    }
    else{
        nodo* anterior=_primero;
        int i=0;
        while(i<posicion-1){
            anterior=anterior->siguiente;
            i++;
        }
        nodo* borrar=anterior->siguiente;

        if (_cursor == borrar) {

            if (borrar->siguiente != nullptr) {
                _cursor = borrar->siguiente;
            } else {
                _cursor = anterior;
            }
        }

        anterior->siguiente=borrar->siguiente;

        if(borrar->siguiente != nullptr){
            borrar->siguiente->anterior = anterior;
        }



        delete borrar;

    }
    _longitud--;
}
template <typename T>
void Lista<T>::borrarUltimo(){
    borrarIesimo(_longitud-1);
}

template <typename T>
T Lista<T>::cursor(){
    return _cursor->elemento;
}

template <typename T>
void Lista<T>::avanzar(){
    if(_cursor != nullptr && _cursor->siguiente != nullptr){
        _cursor= _cursor->siguiente;
    }
}

template <typename T>
void Lista<T>::retroceder(){
    if(_cursor != nullptr && _cursor->anterior != nullptr){
        _cursor=_cursor->anterior;
    }
}

#endif
