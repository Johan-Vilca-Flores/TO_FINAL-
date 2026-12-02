# Estado del proyecto — ClinicaMVC-CPP

## Objetivo

Prototipo académico en C++17 para demostrar el registro básico de consultas clínicas, cálculo de tarifas por seguro y persistencia local. Incluye una versión de consola y una ventana Qt Widgets opcional que reutiliza las mismas reglas y el mismo CSV.

## Estado actual

Implementado:

- Menú de consola para registrar consultas, listar registros y consultar el resumen de caja.
- Búsqueda de consultas por nombre completo o parcial, sin distinguir mayúsculas en letras sin tilde.
- Interfaz gráfica Qt Widgets: registro de consulta, tabla filtrable y resumen de caja, reutilizando el controlador existente.
- Datos de consulta: código, paciente, especialidad, aseguradora, tarifa base y total a pagar.
- Patrón Strategy con tarifas Particular (0%), Seguro privado (20%) y SIS (50%).
- Guardado y carga de consultas en CSV, con comillas escapadas para campos que incluyen comas o comillas.
- Validación de opciones, montos y datos cargados; los errores de archivo se informan explícitamente.
- Compilación con C++17 y compilador MinGW-w64/MSYS2.

No implementado todavía: deshacer, Observer, base de datos ni pruebas automatizadas permanentes.

## Arquitectura inicial

```text
src/main.cpp                              Interfaz de consola y ciclo principal
src/gui_main.cpp                          Punto de entrada de la versión Qt
src/ClinicaWindow.cpp                     Vista gráfica Qt
include/model/Consulta.hpp                Entidad de consulta
include/controller/ClinicaController.hpp  Registro y resumen de consultas
include/strategy/TarifaStrategy.hpp       Estrategias de cálculo por seguro
include/persistence/ArchivoConsultas.hpp  Persistencia CSV
include/view/ClinicaWindow.hpp            Declaración de la vista Qt
CMakeLists.txt                            Compilación de consola y GUI opcional
```

La capa de consola es la vista inicial; el controlador aplica reglas y coordina modelo, tarifas y almacenamiento. El prototipo está deliberadamente acotado: sirve para presentar y verificar el flujo principal, no como sistema clínico listo para producción.

## Cómo probarlo

```powershell
New-Item -ItemType Directory -Force build
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp -o build\ClinicaMVC.exe
.\build\ClinicaMVC.exe
```

Prueba sugerida: registra una consulta de S/ 100 con seguro privado; el total debe ser S/ 80.00. Cierra y vuelve a abrir el programa para confirmar que el registro permanece en `data/consultas.csv`.

## Seguridad y alcance

Usar solo datos ficticios en esta etapa. El CSV local no cifra información y este prototipo no implementa autenticación, permisos ni controles necesarios para almacenar datos reales de salud.

## Próximos hitos

1. Añadir pruebas automatizadas para tarifas, búsqueda y persistencia.
2. Separar la vista de consola y agregar filtros adicionales al historial de consultas.
3. Implementar Command/undo y reportes.
4. Probar manualmente el registro, el filtro y el resumen desde la ventana Qt.

## Continuidad del proyecto final

Actualizado el 2 de diciembre de 2026. Este repositorio será el proyecto final de TO y se usará para preparar una presentación de avance superior al 60 %. El porcentaje y los requisitos concretos deben contrastarse con la rúbrica del curso; no se deben dar por cumplidos solo porque haya varias funciones implementadas.

El usuario aclara que la entrega debe usar las funciones que ya contiene el sistema y que quiere entender qué hace el código, con explicaciones útiles. No ha compartido una rúbrica formal ni una lista más detallada de temas vistos; priorizar que el flujo existente funcione y pueda explicarlo antes de agregar funcionalidades nuevas.

Verificación realizada el 30 de noviembre de 2026: compilación con C++17 y prueba de humo manual en una carpeta temporal con las tres tarifas (S/ 100 -> S/ 100, S/ 80 y S/ 50), listado, resumen total de S/ 230 y persistencia al reiniciar.

Avance del 2 de diciembre de 2026: se añadió la búsqueda de consultas por nombre completo o parcial (sin distinguir mayúsculas en letras sin tilde), opción 4 del menú. Se probó compilación C++17, dos coincidencias parciales y el caso sin resultados en un directorio temporal. La búsqueda trabaja con los registros que el controlador cargó desde el CSV. Aún no hay suite de pruebas automatizadas permanente.

Avance de GUI del 2 de diciembre de 2026: se creó una vista Qt Widgets con campos de registro, selector de seguro, tabla de consultas, filtro por paciente y resumen de caja. La versión de consola se mantiene. Se añadió CMake con la opción `BUILD_GUI=ON`; Qt no es requisito para compilar la consola. Se instalaron Qt 6 Widgets y CMake en el toolchain MSYS2 UCRT64 y se compiló tanto el target GUI como el de consola. La ventana arrancó en modo offscreen desde una carpeta temporal; la interacción de registro/búsqueda en GUI aún requiere validación manual en escritorio.

### Forma de trabajo

- Mantener este archivo como memoria del estado real, las decisiones, los pendientes y cómo ejecutar/verificar el proyecto.
- Avanzar sobre la arquitectura y las funciones ya registradas arriba, sin reemplazarlas ni añadir conceptos ajenos a lo visto en el curso.
- Explicar cada cambio en español: qué problema resuelve, cómo funciona, qué concepto de programación aplica y cómo defenderlo en la presentación. Mantener explicaciones útiles sin llenar el código de comentarios obvios.
- Para cada hito, dejar instrucciones de compilación/prueba y una guía breve para que el estudiante pueda estudiar el código y explicarlo con sus propias palabras.
- Antes de priorizar funciones nuevas, revisar la rúbrica, los temas exigidos y los temas ya vistos en clase. Si no se proporcionan, proponer el siguiente paso de menor riesgo y explicitar la suposición.
- Actualizar el estado y los hitos de este archivo cuando se implementen o verifiquen cambios; distinguir claramente lo terminado de lo propuesto.

### Ruta de avance propuesta

1. Confirmar criterios de evaluación y alcance de la entrega.
2. Fortalecer y verificar el flujo existente con pruebas de tarifas y persistencia.
3. Completar compilación y prueba de arranque de la GUI Qt.
4. Añadir pruebas automatizadas y separar la vista de consola si corresponde a los temas solicitados.
5. Añadir Command/deshacer y reportes solo si el tiempo y la rúbrica lo justifican.

La ruta es una propuesta para ordenar el trabajo, no una afirmación de que los hitos estén completados ni de que el proyecto ya alcance el porcentaje requerido.
