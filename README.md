# Sistema Integral de Gestión Clínica

**ClinicaMVC-CPP** es un prototipo académico en C++17 para registrar consultas y calcular sus tarifas según el seguro. Incluye una versión de consola y una primera ventana gráfica con Qt Widgets.

> **Demo:** usa únicamente datos ficticios. El prototipo no está preparado para almacenar información médica real.

## Lo que ya funciona

- Registrar consultas con paciente, especialidad y tarifa base.
- Aplicar estrategias de tarifa: particular (0%), seguro privado (20%) y SIS (50%).
- Listar consultas y ver un resumen de caja.
- Buscar consultas por nombre completo o parcial; la búsqueda no distingue mayúsculas en letras sin tilde.
- Guardar y cargar registros desde `data/consultas.csv`.
- Validar opciones y montos ingresados.
- Abrir una ventana Qt para registrar consultas, filtrar el historial y ver el resumen de caja.

Los datos se guardan en la carpeta desde la que se ejecuta el programa. No ingreses información real de pacientes.

## Compilar y ejecutar en Windows

La versión de consola solo necesita un compilador C++17, por ejemplo MinGW-w64/MSYS2.

```powershell
New-Item -ItemType Directory -Force build
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp -o build\ClinicaMVC.exe
.\build\ClinicaMVC.exe
```

Al iniciar, usa el menú para registrar una consulta, listar los registros o revisar el resumen de caja. Para una prueba rápida, registra una tarifa de `100`, selecciona seguro privado y verifica que el monto a pagar sea `80.00`.

### Compilar la ventana gráfica

La interfaz gráfica usa Qt 6 Widgets, CMake y Ninja. En MSYS2 instala los paquetes `mingw-w64-ucrt-x86_64-qt6-base` y `mingw-w64-ucrt-x86_64-cmake`. Abre la terminal **MSYS2 UCRT64** para que el compilador y las bibliotecas Qt estén disponibles.

Desde la carpeta del proyecto:

```bash
cmake -S . -B build-gui -G Ninja -DBUILD_GUI=ON
cmake --build build-gui
./build-gui/ClinicaMVC-GUI.exe
```

La versión de consola sigue disponible como `ClinicaMVC-Consola.exe` en la carpeta de compilación. Qt es opcional: CMake no busca Qt a menos que se configure con `-DBUILD_GUI=ON`.

## Estructura actual

```text
include/
├── controller/ClinicaController.hpp
├── model/Consulta.hpp
├── persistence/ArchivoConsultas.hpp
├── strategy/TarifaStrategy.hpp
└── view/ClinicaWindow.hpp
src/
├── main.cpp
├── gui_main.cpp
└── ClinicaWindow.cpp
```

`ClinicaController` coordina el flujo, `Consulta` representa el modelo, las estrategias calculan tarifas y `ArchivoConsultas` gestiona el CSV. La consola y la ventana Qt son dos vistas que reutilizan el mismo controlador y los mismos datos.

## Guía para estudiar y explicar el código

### Qué hace cada parte

- `src/main.cpp`: muestra el menú, lee y valida lo que escribe el usuario, y presenta resultados. Al registrar, recoge paciente, especialidad, monto y seguro; luego delega el trabajo al controlador.
- `src/ClinicaWindow.cpp`: construye la ventana Qt, captura eventos de botones y búsqueda, y actualiza la tabla. No vuelve a implementar las reglas de negocio.
- `CMakeLists.txt`: compila la consola sin dependencias gráficas y permite habilitar Qt con `BUILD_GUI=ON`.
- `include/model/Consulta.hpp`: define los datos de una consulta: identificador, paciente, especialidad, seguro, monto base y monto final.
- `include/strategy/TarifaStrategy.hpp`: define una operación común para calcular la tarifa. Las estrategias Particular, Seguro privado y SIS aplican, respectivamente, 0 %, 20 % y 50 % de descuento.
- `include/controller/ClinicaController.hpp`: valida los datos, asigna el siguiente identificador, busca consultas por nombre, pide el cálculo a la estrategia, guarda la consulta y la mantiene en memoria para listar y resumir.
- `include/persistence/ArchivoConsultas.hpp`: carga y guarda consultas en CSV. Escapa comas y comillas para que los nombres no rompan las columnas y reporta errores de formato o de archivo.

### Recorrido de un registro

1. La vista de consola o la ventana pide los datos y selecciona la estrategia.
2. El controlador comprueba que los campos obligatorios y el monto sean válidos.
3. La estrategia calcula el monto final y el controlador comprueba el resultado.
4. El controlador asigna un ID, crea una `Consulta` y la persiste en el CSV.
5. La consulta aparece en el listado y su monto final se suma en el resumen de caja.
6. Al iniciar de nuevo desde la misma carpeta, el controlador carga las consultas guardadas.

Para consultar un historial, elige la opción **4** y escribe el nombre completo o una parte del nombre. La búsqueda no distingue mayúsculas en letras sin tilde y muestra todas las coincidencias.

En la ventana Qt, los campos permiten registrar una consulta y el cuadro de búsqueda filtra el historial mientras se escribe.

### Ideas del código que puedes defender

- **MVC básico:** la consola actúa como vista, `ClinicaController` coordina las reglas y `Consulta` es el modelo. Es una separación sencilla para esta demo, no una arquitectura de producción.
- **Interfaz basada en eventos:** Qt ejecuta acciones cuando ocurren eventos, como hacer clic en Registrar o escribir en el filtro; `connect` enlaza esos eventos con la ventana.
- **Reutilización:** la consola y la ventana usan el mismo `ClinicaController`, las mismas estrategias de tarifa y el mismo archivo CSV; la GUI solo cambia la forma de interacción.
- **Strategy y polimorfismo:** el controlador usa la interfaz `TarifaStrategy`; cada estrategia concreta implementa su propio cálculo. Así se puede elegir una tarifa sin poner todos los cálculos dentro del menú.
- **Búsqueda en colecciones:** el controlador recorre el vector de consultas y compara si el texto buscado aparece dentro del nombre del paciente, sin diferenciar mayúsculas en letras sin tilde.
- **Persistencia:** CSV permite conservar y recuperar los registros entre ejecuciones sin una base de datos.
- **Validación y errores:** se rechazan entradas inválidas y se informan problemas de lectura/escritura en lugar de ocultarlos.

### Guion de demostración

1. Explica las responsabilidades del modelo, controlador, estrategias, persistencia y vista.
2. Registra consultas ficticias de S/ 100 con Particular, Seguro privado y SIS. Los importes esperados son S/ 100.00, S/ 80.00 y S/ 50.00.
3. Usa la opción 4 de la consola o el filtro de la ventana para mostrar el historial coincidente.
4. Muestra el resumen de consola; esas tres consultas suman S/ 230.00.
5. Cierra y vuelve a abrir la aplicación desde la misma carpeta; muestra que los registros persisten.
6. Aclara que el programa usa CSV local y solo debe probarse con datos ficticios.

Practica en una carpeta de trabajo cuyos datos puedas modificar: el CSV se guarda en `data/consultas.csv` relativo a la carpeta actual desde la que se ejecuta el programa. No borres ni reemplaces un CSV existente sin hacer antes una copia.

## Siguientes pasos

1. Añadir pruebas automatizadas para tarifas, búsqueda y persistencia.
2. Separar la vista de consola en su propia clase e incorporar filtros adicionales al historial.
3. Implementar deshacer con Command y `std::stack`.
4. Mejorar la interfaz gráfica según la rúbrica de evaluación.

## GitHub Pages

La documentación está preparada para [GitHub Pages](https://johan-vilca-flores.github.io/TO_FINAL-/). Si aún no aparece publicada, abre **Settings → Pages**, selecciona **GitHub Actions** como origen y vuelve a ejecutar **Deploy GitHub Pages** en la pestaña **Actions**.
