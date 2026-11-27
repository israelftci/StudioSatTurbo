# Studio Sat Turbo

Plugin de saturación para mezcla y mastering. Tiene dos etapas de saturación que se
mezclan entre sí, una cálida y una fría, y antes de ellas un filtro de paso alto y un
filtro de paso bajo para limpiar la señal antes de saturarla. Al final hay un control de
salida para compensar el nivel.

Trabaja en estéreo, sin interfaz propia: usa la ventana genérica del host, así que los
cinco controles aparecen con nombre y valor como cualquier otro parámetro.

![Studio Sat Turbo abierto en Ardour](recursos/StudioSatTurbo.png)

Autoría:

- Creado por Israel Torres para Aliento Studio.
- Contacto: alientostd@gmail.com
- Sitio: https://alientostudio.com
- Versión: 1.1.2
- Formatos: VST3 y CLAP en Linux, Windows y macOS. Audio Unit en macOS.

## Los controles

- **Warm**: cantidad de saturación cálida, de 0 a 100 por ciento.
- **Cold**: cantidad de saturación fría, de 0 a 100 por ciento.
- **High Pass**: filtro de paso alto previo a la saturación. En 0 queda apagado; de 1 en
  adelante barre de 20 a 800 Hz.
- **Low Pass**: filtro de paso bajo previo a la saturación. En 0 queda apagado; de 1 en
  adelante barre de 20 000 a 2 000 Hz.
- **Output (dB)**: nivel de salida, de menos 6 a más 6 decibelios, en pasos de 1 dB.

El estado neutro es todo en 0 y la salida en 0 dB. Con esos valores el plugin no cambia el
sonido: ambas saturaciones quedan apagadas y los dos filtros quedan fuera. Los valores se
guardan en la sesión del host y se pueden automatizar. En la interfaz los números se
muestran enteros o con un decimal en la salida; los cálculos internos trabajan en precisión
doble.

## Cómo está organizado el código

El proyecto está partido en un núcleo de audio y una envoltura por formato. El núcleo no
incluye cabeceras de ningún formato y las envolturas no hacen procesamiento de audio.

- `StudioSatTurbo.h`: declaración de la clase, parámetros y estado del filtro.
- `StudioSatTurboProc.cpp`: todo el procesamiento de audio.
- `StudioSatTurboVST3.cpp`: envoltura de VST3.
- `StudioSatTurboCLAP.cpp`: envoltura de CLAP.
- `StudioSatTurboAU.cpp`: envoltura de Audio Unit para macOS.
- `au-info.plist`: datos del paquete de Audio Unit.
- `CMakeLists.txt`: construcción de los formatos según el sistema.
- `LICENSE`: texto de la licencia.

## Dependencias que hay que instalar

El repositorio trae solo el código. Cada persona consigue sus dependencias por su cuenta.

- **SDK de VST3**, versión 3.8.1.
- **Cabecera de CLAP**, versión 1.2.10.
- **CMake**, versión 3.25 o superior.
- **Compilador de C++17**: GCC o Clang en Linux, MSVC en Windows, Clang de Xcode en macOS.
- **Xcode**, solo si se quiere construir el Audio Unit en macOS.

El Audio Unit usa la envoltura que trae el propio SDK de VST3, así que no hace falta
ningún SDK adicional. No se requiere ninguna otra biblioteca.

## Dónde se acomodan las dependencias

El archivo de construcción busca las dependencias en una carpeta llamada `Dependencias`
que debe quedar al lado de la carpeta donde está el código, es decir, un nivel arriba. Si
se trabaja con la estructura completa del proyecto, la distribución queda así:

```
NombreDelProyecto/
├── Codigo Fuente/
│   └── recursos/         (imágenes que usa este README)
├── Dependencias/
│   ├── clap/             (cabecera de CLAP, versión 1.2.10)
│   ├── vst3sdk/          (SDK de VST3, versión 3.8.1)
│   └── build/            (carpeta de compilación, se crea sola)
└── Binarios/             (aquí quedan los archivos ya compilados)
```

Si se clona el repositorio tal cual, conviene crear una carpeta contenedora, clonar dentro
de ella con el nombre `Codigo Fuente` y crear `Dependencias` como carpeta hermana. Así
queda la misma estructura y no hay que tocar nada del código:

```
mkdir StudioSatTurbo
cd StudioSatTurbo
git clone https://github.com/israelftci/StudioSatTurbo.git "Codigo Fuente"
mkdir Dependencias
```

De la cabecera de CLAP se necesita la carpeta `include` completa dentro de
`Dependencias/clap`. Del SDK de VST3 se necesita el contenido completo del SDK dentro de
`Dependencias/vst3sdk`, sin recortar carpetas.

## Compilación en Linux

Con las dependencias ya colocadas, desde la carpeta del proyecto:

```
cmake -S "Codigo Fuente" -B Dependencias/build -DCMAKE_BUILD_TYPE=Release
cmake --build Dependencias/build -j4
```

La compilación produce dos archivos:

- El paquete `Studio Sat Turbo.vst3` dentro de `Dependencias/build`.
- El archivo `Studio Sat Turbo.clap` dentro de `Dependencias/build/CLAP`.

Si no aparecen a la vista, se localizan con:

```
find Dependencias/build -name "*.vst3" -o -name "*.clap"
```

## Compilación en Windows

El mismo archivo de construcción detecta Windows y usa el archivo de entrada y los
parámetros de MSVC. Con el compilador de Visual Studio instalado, desde la carpeta del
proyecto:

```
cmake -S "Codigo Fuente" -B Dependencias/build -G "Visual Studio 17 2022" -A x64
cmake --build Dependencias/build --config Release -j4
```

Se generan el paquete de VST3 y el archivo de CLAP, ambos de 64 bits.

## Compilación en macOS

En macOS se puede construir VST3 y CLAP de la misma forma que en Linux, y el Audio Unit
solo se genera con Xcode. La construcción del AU necesita el generador de Xcode y la
variable `XCODE` activa:

```
cmake -S "Codigo Fuente" -B Dependencias/build -G Xcode
cmake --build Dependencias/build --config Release
```

Si solo se quiere VST3 y CLAP, se compila con el generador normal y sin la parte del AU.

## Instalación

Linux:

- Copiar la carpeta `Studio Sat Turbo.vst3` a `~/.vst3`.
- Copiar el archivo `Studio Sat Turbo.clap` a `~/.clap`.

Windows:

- Copiar la carpeta `Studio Sat Turbo.vst3` a `C:\Program Files\Common Files\VST3`.
- Copiar el archivo `Studio Sat Turbo.clap` a `C:\Program Files\Common Files\CLAP`.

macOS:

- Copiar la carpeta `Studio Sat Turbo.vst3` a `/Library/Audio/Plug-Ins/VST3`.
- Copiar el archivo `Studio Sat Turbo.clap` a `/Library/Audio/Plug-Ins/CLAP`.
- Copiar el componente de Audio Unit a `/Library/Audio/Plug-Ins/Components`.

## Uso

En el host se agrega como efecto en la pista o en el bus, desde el menú de plugins.
Aparece con el nombre Studio Sat Turbo en la categoría de efectos. Al abrirlo se ven los
cinco controles. El valor se puede arrastrar o escribir a mano con doble clic sobre el
número. La imagen del inicio muestra la ventana del plugin abierta en Ardour.

Orden recomendado para empezar:

1. Dejar todo en 0 y la salida en 0 dB, y comparar con el plugin apagado.
2. Limpiar la señal con High Pass y Low Pass antes de saturar, para que la saturación no
   trabaje sobre lo que no interesa.
3. Subir Warm para el color cálido o Cold para el color frío, de a poco.
4. Compensar el nivel con Output hasta que el plugin suene al mismo volumen que la señal
   original.

## Uso del código, créditos y forks

El código se puede usar, estudiar, modificar y redistribuir. No es de uso libre sin
condiciones: se pide mantener la autoría.

- **Crédito obligatorio.** Cualquier uso del código, del plugin o de una versión modificada
  debe indicar que el trabajo original es de Israel Torres para Aliento Studio.
- **Producciones.** Si el plugin se usa en una producción musical, audiovisual, en vivo o
  de cualquier otro tipo, se debe hacer referencia al plugin y a su autor en los créditos
  de esa producción, en el lugar donde se acreditan las herramientas utilizadas.
- **Forks y derivados.** Toda versión modificada, derivada o fork debe mostrar en una
  ventana visible, dentro del propio plugin, la autoría inicial con este texto como base:

  ```
  Basado en Studio Sat Turbo
  Creado por Israel Torres para Aliento Studio
  ```

  Esa ventana debe quedar a la vista del usuario, no escondida en un archivo de texto ni en
  un comentario del código.
- **Nombre y datos de autoría.** No se deben borrar ni alterar los datos de autoría que ya
  están en el código. Si se agregan modificaciones, se agrega el crédito de quien las hizo
  y se conserva el original.
- **Licencia.** El proyecto se publica bajo la GNU General Public License, versión 3. El
  texto completo está en el archivo `LICENSE`, y sus condiciones se aplican junto con los
  créditos descritos arriba.

Cualquier duda sobre estos términos se consulta antes de publicar una versión modificada.
