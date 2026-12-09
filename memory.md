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

Pendiente en el sistema: actualizar y eliminar consultas con persistencia; incorporar dos patrones adicionales justificados; aclarar mejor la separación MVC/POO; añadir pruebas automatizadas. La guía no exige una base de datos si se justifica un almacenamiento apropiado, por lo que se conserva CSV.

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

1. Completar actualización y eliminación de consultas con persistencia.
2. Aclarar MVC/POO y escoger dos patrones adicionales justificados, de categorías distintas a Strategy.
3. Añadir pruebas automatizadas y verificar la interacción de la GUI en escritorio.
4. Preparar capturas, diagramas, documento técnico y diapositivas requeridos.
5. Considerar Command/undo y reportes solo si aportan a la rúbrica y hay tiempo.

## Continuidad del proyecto final

Actualizado el 3 de diciembre de 2026. Este repositorio será el proyecto final de TO y se usará para preparar la entrega de acuerdo con la guía oficial. No afirmar cumplimiento de puntaje ni porcentaje sin comprobar cada requisito.

El usuario quiere entender qué hace el código, con explicaciones útiles, y avanzar sin perder las funciones existentes. Usar la guía oficial recibida el 3 de diciembre como rúbrica de trabajo.

El 3 de diciembre de 2026 se recibió la guía oficial `C:\Users\vilca\Downloads\Practica 7 2026 (1).pdf` (Práctica 07, MVC y patrones de diseño). Requisitos confirmados: aplicación funcional orientada a objetos; MVC claramente separada y demostrable; mínimo tres patrones con justificación (se recomienda cubrir categorías distintas); operaciones CRUD cuando correspondan; validación, excepciones, lógica de negocio y persistencia; repositorio con código, configuración e instrucciones y capturas; diapositivas con diez contenidos indicados; documento técnico con diagramas MVC y de clases; demostración y sustentación de todos los integrantes. La rúbrica suma 20 puntos: funcionamiento 4, MVC 4, patrones 4, POO 2, repositorio/documentación 2, diapositivas 2 y sustentación 2.

Brechas según comparación con el estado del repositorio al 3 de diciembre: solo Strategy está implementado de forma explícita (faltan al menos dos patrones justificados); hay alta/carga/listado/búsqueda, pero no actualización ni eliminación; MVC tiene las vistas y el controlador, aunque el modelo `Consulta` es principalmente una `struct` de datos y la separación de reglas necesita hacerse más evidente; no hay suite de pruebas automatizadas; faltan capturas de la aplicación, diapositivas y documento técnico con diagramas MVC y clases. La GUI compila y arranca en modo offscreen, pero falta verificar su flujo interactivo en escritorio. El CSV local satisface el requisito de persistencia apropiada.

Orden acordado para continuar: **cambios al sistema**: (1) implementar actualización/eliminación y guardarlas en CSV, con pruebas; (2) hacer más explícita y defendible la separación MVC/POO; (3) agregar dos patrones más con propósito real y de categorías distintas a Strategy. Factory Method (creacional) para crear estrategias de tarifa y Adapter (estructural) para desacoplar el controlador del CSV son ideas iniciales que deben diseñarse correctamente antes de implementarse. **Entregables académicos**: verificar la interacción GUI en escritorio; preparar capturas, diagramas MVC y clases, documento técnico, diapositivas y ensayo de sustentación. No afirmar cumplimiento de puntaje o porcentaje sin verificar cada requisito.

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

1. Hacer explícita y defendible la arquitectura MVC/POO.
2. Implementar dos patrones adicionales a Strategy que respondan a necesidades reales y cubran categorías distintas.
3. Completar actualización/eliminación y añadir pruebas automatizadas.
4. Validar la interacción gráfica y preparar capturas, diagramas, documento técnico y diapositivas.
5. Ensayar la demostración y las preguntas técnicas con todos los integrantes.

La ruta es una propuesta para ordenar el trabajo, no una afirmación de que los hitos estén completados ni de que el proyecto ya alcance el porcentaje requerido.
