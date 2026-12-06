<!-- translation: README.md f2afd3d2c1f3562e -->
<img src="../../res/app.ico" width="64" alt="Icono de Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · **Español** · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Esta traducción se hizo con ayuda de IA. El [original en inglés](../../README.md) es el que vale.

**Version 0.2.2** · Licencia MIT · [Changelog](../../CHANGELOG.md) · [Seguridad](SECURITY.md) · [Colaborar](CONTRIBUTING.md) · [Accesibilidad](ACCESSIBILITY.md) · [Wiki](../../wiki/es/Home-es.md)

Un pequeño programa de la bandeja del sistema para Windows que recuerda la distribución de tus pantallas,
duplicación incluida, y la vuelve a poner cuando un monitor o un televisor que estaba apagado se enciende de nuevo.

<img src="../../docs/window.png" width="480" alt="La ventana de Display Warden: la distribución guardada como un pequeño mapa de las pantallas, el estado, tres interruptores y los botones Volver a guardar y Restaurar ahora">

> [!NOTE]
> **Versión temprana.** La lógica está cubierta por pruebas automáticas, pero hasta ahora solo se ha probado
> en unas pocas configuraciones reales. Si algo no funciona en la tuya, [abre un issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)
> con las líneas del archivo de registro.

## El problema

Tienes un monitor duplicado en un televisor y quizá un segundo monitor al lado. Apagas el monitor para jugar
en el televisor, o el televisor para trabajar en el escritorio. En el momento en que una pantalla se apaga,
deja de enviar su señal de *hot-plug*, Windows cree que la desconectaron y reorganiza el escritorio:
duplicación desactivada, otra pantalla principal, ventanas movidas. Si vuelves a encender la pantalla, la
distribución sigue rota.

Ningún programa puede impedir que Windows reaccione, porque la propia pantalla dice «ya no estoy». Display
Warden limpia después: en cuanto todas las pantallas de la distribución guardada vuelven, la restablece.
Si quieres que Windows ni siquiera se entere, consulta [Sin ningún software](#sin-ningún-software).

## Cómo usarlo

1. Descarga `DisplayWarden-<version>-setup.exe` del [último release](https://github.com/Rheinwolf/display-warden/releases/latest).
   Windows SmartScreen puede avisarte porque el programa no está firmado: elige
   **Más información → Ejecutar de todas formas**. El release indica las sumas de comprobación SHA256,
   para que puedas verificar que tu descarga es la compilada a partir de este repositorio (consulta [SECURITY.md](SECURITY.md)).
2. El instalador muestra dónde se instalará (solo para tu cuenta de Windows: sin permisos de administrador,
   sin .NET, sin internet) y tres interruptores: **Iniciar con Windows**, **Entrada en el menú Inicio** y
   **Acceso directo en el escritorio**. Haz clic en **Instalar** y después en **Iniciar Display Warden**.
3. Se abre la ventana de Display Warden y aparece un icono con dos pantallas en el área de notificación,
   abajo a la derecha (quizá detrás de **^**).
4. Enciende todas las pantallas y configúralas como quieras en la configuración de pantalla de Windows.
5. Haz clic en **Guardar distribución** en la ventana.

<img src="../../docs/setup.png" width="480" alt="El instalador: la carpeta de instalación, los interruptores Iniciar con Windows, Entrada en el menú Inicio y Acceso directo en el escritorio, y el botón Instalar">

También puedes saltarte el instalador: `DisplayWarden-<version>-portable.exe`, del mismo release, es el programa solo. Ponlo en
una carpeta que se quede ahí, por ejemplo `C:\Tools`, y ejecútalo; **Iniciar con Windows** es entonces un
interruptor de la ventana.

A partir de ahí:

- Una pantalla se apaga: Display Warden espera y no cambia nada mientras falte una pantalla de la distribución guardada.
- La pantalla se vuelve a encender: unos 3 segundos después se restablece la distribución guardada. Un parpadeo breve es normal.
- Cambias tú mismo la distribución mientras todas las pantallas están encendidas (girar una pantalla, otra
  resolución, Win+P): también se vuelve a poner, y una notificación te lo dice. Haz clic en ella para mantener
  tu cambio con un solo clic o para pausar Display Warden mientras cambias más.
- Cambiaste la distribución mientras Display Warden no estaba en marcha: en su siguiente inicio se vuelve a
  poner la distribución guardada, y la notificación te ofrece igualmente mantener la tuya.
- Un juego en pantalla completa exclusiva cambia la resolución: Display Warden no lo toca hasta que el juego termina.

## La ventana

Un clic en el icono o en una de sus notificaciones abre la ventana; iniciar Display Warden por segunda vez
hace lo mismo. Muestra:

- **La distribución guardada** como un pequeño mapa de las pantallas, con cuándo se guardó y **Volver a guardar**.
- **El estado:** todo como está guardado, esperando una pantalla, algo difiere, en pausa o un error.
  Mensajes como «Distribución de pantallas restaurada» aparecen aquí mientras la ventana está abierta.
- **Tres interruptores:** restaurar automáticamente, mostrar notificaciones, iniciar con Windows.
- **Abrir archivo de registro**, **Restaurar ahora**, un menú de idioma (se recuerda para la próxima vez) y un
  enlace a esta página.
- Después de que se deshiciera un cambio tuyo: **Mantener mi cambio** lo vuelve a aplicar y lo guarda; **Pausar**
  deja de vigilar mientras cambias más; luego **Guardar nueva distribución** lo guarda y la vigilancia vuelve a
  empezar, o **Cancelar** trae de vuelta la distribución guardada.

Cerrar la ventana (**×**, Esc o Alt+F4) solo la oculta: Display Warden sigue vigilando en el área de
notificación. Para salir, clic con el botón derecho en el icono → **Salir**.

## El menú

Haz clic con el botón derecho en el icono (o selecciónalo con el teclado y pulsa Mayús+F10 o la tecla de menú).

| Entrada | Qué hace |
|---|---|
| **Abrir Display Warden** | Abre la ventana. Un clic en el icono hace lo mismo. |
| **Guardar distribución actual** | Recuerda la distribución tal como está ahora y sustituye la anterior. |
| **Restaurar distribución ahora** | Restablece la distribución guardada al instante. Un doble clic en el icono hace lo mismo. |
| **Restaurar automáticamente** | Desactivado = en pausa. Útil si quieres otra distribución durante un rato. |
| **Mostrar notificaciones** | Activa o desactiva los pequeños mensajes «Distribución de pantallas restaurada». Los errores siempre se muestran. |
| **Iniciar con Windows** | Inicia Display Warden cuando inicias sesión (solo para tu usuario). |
| **Abrir archivo de registro** | Lo que Display Warden vio e hizo, con la hora. Añádelo a los informes de errores. |
| **Abrir carpeta de datos** | `%APPDATA%\DisplayWarden`, con la distribución guardada y el registro. |

Mientras la restauración automática esté activada y estén todas las pantallas, se deshace **cada** cambio en
la distribución, también los tuyos: Display Warden no puede saber quién lo hizo. Eso sí, te lo dice en una
notificación; haz clic en ella y elige **Mantener mi cambio**. O haz el cambio y vuelve a elegir
**Guardar distribución actual**.

## Qué guarda y restaura

Qué pantallas están encendidas, cuáles duplican a cuáles, la posición de cada pantalla, la resolución, la
frecuencia de actualización, la rotación y la pantalla principal. **No** toca HDR, la configuración de color,
el escalado (DPI) ni dónde están tus ventanas.

Las pantallas se reconocen por la tarjeta gráfica y el puerto al que están conectadas, no por su nombre. Una
pantalla cambiada a otro puerto cuenta como una pantalla distinta: guarda la distribución otra vez después de recablear.

## Línea de comandos

| Comando | Qué hace |
|---|---|
| `DisplayWarden.exe --save` | Guarda la distribución actual y se cierra. |
| `DisplayWarden.exe --restore` | Restablece la distribución guardada una vez y se cierra (código de salida 0 = hecho). |
| `DisplayWarden.exe --lang de` | Se inicia en un idioma distinto al de Windows (o al elegido en la ventana). |
| `DisplayWarden.exe --autostart` | Se inicia en el área de notificación sin abrir la ventana. **Iniciar con Windows** usa esto. |
| `DisplayWarden-<version>-setup.exe --quiet` | Instala sin ventana (código de salida 0 = hecho). Añade `--dir <carpeta>`, `--no-startup`, `--no-menu`, `--desktop` o `--lang <código>` según haga falta. |
| `uninstall.exe --uninstall --quiet` | En la carpeta de instalación: quita Display Warden sin ventana. Añade `--purge` para borrar también la distribución guardada y el registro. |

## Sin ningún software

No se puede decirle a Windows que ignore una pantalla que se apaga, pero la pantalla o un pequeño adaptador
pueden mantener viva la señal de hot-plug:

- **El propio menú de la pantalla:** muchos monitores tienen una opción como *Deep Sleep*, *Auto standby* o
  *ahorro de energía DP/HDMI*. **Desactivarla** suele hacer que la pantalla siga siendo visible para Windows
  mientras está apagada.
- **Un emulador de EDID** (también llamado *HDMI dummy* o *bloqueador de hot-plug*): un pequeño adaptador entre
  el PC y la pantalla que le dice siempre al PC «aquí hay una pantalla». Así Windows nunca reorganiza nada.

Display Warden funciona bien junto con cualquiera de los dos.

## Herramientas similares

| Herramienta | Restaura por sí sola | Duplicación |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | sí | no |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | no, mediante acceso directo | sí |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | no, con un clic | no se menciona |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | no, mediante comando | no |
| [DisplayFusion](https://www.displayfusion.com/) (de pago) | con desencadenadores | sí |

Display Warden existe porque ninguna de ellas hacía ambas cosas en la configuración para la que se escribió.

## Privacidad

Display Warden no envía nada a ninguna parte y no hace conexiones de red, y el instalador tampoco. Lee la
distribución de pantallas de Windows y escribe dos archivos en `%APPDATA%\DisplayWarden`: la distribución
guardada y un registro. Su configuración, incluido el idioma elegido en la ventana, está en el registro de
Windows en `HKEY_CURRENT_USER\Software\DisplayWarden`, y la entrada de inicio automático en
`...\CurrentVersion\Run`.

El instalador pone el programa y `uninstall.exe` en `%LOCALAPPDATA%\Programs\Display Warden` (o en la carpeta
que elijas), los accesos directos que elijas en tu menú Inicio y en tu escritorio, y la entrada de
**Configuración → Aplicaciones** en `HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`. Todo ello
pertenece solo a tu cuenta de Windows.

## Cómo quitarlo

**Instalado con el instalador:** Configuración → Aplicaciones → Aplicaciones instaladas → Display Warden →
**Desinstalar**. El desinstalador quita el programa, sus accesos directos y su entrada de inicio automático;
marca **Borrar también la distribución guardada y el archivo de registro** para no dejar nada.

**Solo el exe:** clic con el botón derecho → desactiva **Iniciar con Windows** → **Salir**. Después borra el
exe y la carpeta `%APPDATA%\DisplayWarden`. Lo único que queda es la clave de configuración mencionada
arriba, que puedes borrar con el Editor del Registro.

## Estadísticas del proyecto

Cuánto ha crecido Display Warden se puede ver en el [README en inglés](../../README.md#project-statistics)
(allí los números se mantienen actualizados automáticamente).

## Compilarlo tú mismo

Consulta [CONTRIBUTING.md](CONTRIBUTING.md#compilar). En resumen: `sh build.sh` con MinGW-w64.
