/*
    Proyecto: Microservicio básico con formulario en C++
    Curso: Estructuras de Datos

    Objetivo:
    - Crear un servidor web sencillo.
    - Procesar datos enviados desde un formulario HTML.
    - Almacenar información usando estructuras de datos.
    - Comprender cómo funciona un servicio web en C++.
*/

#include <iostream>      // Entrada y salida estándar
#include <vector>        // Estructura de datos dinámica
#include <queue>         // Estructura FIFO
#include <cstdlib>       // Manejo de variables de entorno
#include "httplib.h"     // Librería para crear servidor HTTP

using namespace std;

int main() {

    /*
        Creamos el objeto servidor.
        Este objeto se encargará de escuchar peticiones HTTP.
    */
    httplib::Server app;

    /*
        ESTRUCTURAS DE DATOS UTILIZADAS
    */

    // Vector para almacenar registros de personas (nombre y edad)
    // Se usa vector porque:
    // - Permite crecimiento dinámico
    // - Acceso rápido por índice
    vector<pair<string,int>> personas;

    // Cola (FIFO) para registrar historial de acciones
    // Se usa queue porque:
    // - El primero en entrar es el primero en salir
    // - Representa secuencia de eventos
    queue<string> historial;


    /*
        RUTA 1: Página principal
        Método GET
        Devuelve un formulario HTML simple
    */
    app.Get("/", [](const httplib::Request&, httplib::Response& res) {

        string html = R"(

            <html>
            <head>
                <title>Formulario C++</title>
            </head>

            <body>
                <h2>Registro de Personas</h2>

                <form action="/guardar" method="POST">
                    Nombre:
                    <input type="text" name="nombre"><br><br>

                    Edad:
                    <input type="number" name="edad"><br><br>

                    <input type="submit" value="Enviar">
                </form>

                <br>
                <a href="/ver">Ver registros almacenados</a>
            </body>

            </html>

        )";

        // Se envía contenido tipo HTML al navegador
        res.set_content(html, "text/html");
    });



    /*
        RUTA 2: Procesar formulario
        Método POST
        Recibe datos enviados desde el formulario
    */
    app.Post("/guardar", [&](const httplib::Request& req,
                             httplib::Response& res) {

        // Obtener parámetros enviados desde el formulario
        string nombre = req.get_param_value("nombre");
        int edad = stoi(req.get_param_value("edad"));

        /*
            Insertar datos en el vector
            push_back agrega un nuevo elemento al final
        */
        personas.push_back({nombre, edad});

        /*
            Registrar acción en la cola
            FIFO: el primero en registrarse será el primero en procesarse
        */
        historial.push("Registro agregado: " + nombre);

        // Respuesta al usuario
        res.set_content(
            "<h3>Registro guardado correctamente</h3>"
            "<a href='/'>Volver</a>",
            "text/html"
        );
    });



    /*
        RUTA 3: Mostrar registros almacenados
        Método GET
    */
    app.Get("/ver", [&](const httplib::Request&,
                        httplib::Response& res) {

        string html = "<h2>Personas registradas</h2><ul>";

        /*
            Recorrido del vector usando ciclo for-each
            Se muestran todos los elementos almacenados
        */
        for (auto &p : personas) {
            html += "<li>" + p.first +
                    " - Edad: " + to_string(p.second) +
                    "</li>";
        }

        html += "</ul>";

        // Mostrar total de registros
        html += "<h3>Total registros: " +
                to_string(personas.size()) +
                "</h3>";

        html += "<br><a href='/'>Volver</a>";

        res.set_content(html, "text/html");
    });



    /*
        CONFIGURACIÓN DEL PUERTO
        En entornos cloud (como Render),
        el puerto es asignado mediante variable de entorno.
    */
    const char* p = getenv("PORT");

    // Si existe la variable PORT, usarla
    // Si no, usar 8080 por defecto (para pruebas locales)
    int port = p ? stoi(p) : 8080;

    cout << "Servidor activo en puerto: "
         << port << endl;

    /*
        0.0.0.0 permite que el servidor
        acepte conexiones externas.
        Es obligatorio para despliegues en nube.
    */
    app.listen("0.0.0.0", port);

    return 0;
}
