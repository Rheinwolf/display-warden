<!-- translation: README.md b92deb6755f372ac -->
<img src="../../res/app.ico" width="64" alt="Icono de Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · **Español** · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Esta traducción se hizo con ayuda de IA. El [original en inglés](../../README.md) es el que vale.

**Version 0.0.3** · Licencia MIT · [Changelog](../../CHANGELOG.md) · [Seguridad](SECURITY.md) · [Colaborar](CONTRIBUTING.md) · [Accesibilidad](ACCESSIBILITY.md) · [Wiki](../../wiki/es/Home-es.md)

Un pequeño programa de la bandeja del sistema para Windows que recuerda la distribución de tus pantallas,
duplicación incluida, y la vuelve a poner cuando un monitor o un televisor que estaba apagado se enciende de nuevo.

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

1. Descarga `DisplayWarden.exe` del [último release](https://github.com/Rheinwolf/display-warden/releases/latest)
   y ponlo en una carpeta que se quede ahí, por ejemplo `C:\Tools`. Sin instalación, sin .NET, sin
   permisos de administrador.
2. Ejecútalo. Windows SmartScreen puede avisarte porque el exe no está firmado: elige
   **Más información → Ejecutar de todas formas**. El release indica la suma de comprobación SHA256 del exe,
   para que puedas verificar que tu descarga es la compilada a partir de este repositorio (consulta [SECURITY.md](SECURITY.md)).
3. Aparece un icono con dos pantallas en el área de notificación, abajo a la derecha (quizá detrás de **^**).
4. Enciende todas las pantallas y configúralas como quieras en la configuración de pantalla de Windows.
5. Haz clic con el botón derecho en el icono → **Guardar distribución actual**.
6. Haz clic con el botón derecho → **Iniciar con Windows**, si lo quieres.

A partir de ahí:

- Una pantalla se apaga: Display Warden espera y no cambia nada mientras falte una pantalla de la distribución guardada.
- La pantalla se vuelve a encender: unos 3 segundos después se restablece la distribución guardada. Un parpadeo breve es normal.
- Algo más se desvía mientras están todas las pantallas (por ejemplo, un juego cambió la distribución): también se vuelve a poner.

## El menú

| Entrada | Qué hace |
|---|---|
| **Guardar distribución actual** | Recuerda la distribución tal como está ahora y sustituye la anterior. |
| **Restaurar distribución ahora** | Restablece la distribución guardada al instante. Un doble clic en el icono hace lo mismo. |
| **Restaurar automáticamente** | Desactivado = en pausa. Útil si quieres otra distribución durante un rato. |
| **Mostrar notificaciones** | Activa o desactiva los pequeños mensajes «Distribución de pantallas restaurada». Los errores siempre se muestran. |
| **Iniciar con Windows** | Inicia Display Warden cuando inicias sesión (solo para tu usuario). |
| **Abrir archivo de registro** | Lo que Display Warden vio e hizo, con la hora. Añádelo a los informes de errores. |
| **Abrir carpeta de datos** | `%APPDATA%\DisplayWarden`, con la distribución guardada y el registro. |

Mientras la restauración automática esté activada y estén todas las pantallas, se deshace **cada** cambio en
la distribución, también los tuyos. Para conservar un cambio: hazlo y vuelve a elegir **Guardar distribución actual**.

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
| `DisplayWarden.exe --lang de` | Se inicia en un idioma distinto al de Windows. |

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

Display Warden no envía nada a ninguna parte y no hace conexiones de red. Lee la distribución de pantallas de
Windows y escribe dos archivos en `%APPDATA%\DisplayWarden`: la distribución guardada y un registro. Su
configuración está en el registro de Windows en `HKEY_CURRENT_USER\Software\DisplayWarden`, y la entrada de
inicio automático en `...\CurrentVersion\Run`.

## Cómo quitarlo

Clic con el botón derecho → desactiva **Iniciar con Windows** → **Salir**. Después borra el exe y la carpeta
`%APPDATA%\DisplayWarden`. Lo único que queda es la clave de configuración mencionada arriba, que puedes
borrar con el Editor del Registro.

## Estadísticas del proyecto

Cuánto ha crecido Display Warden se puede ver en el [README en inglés](../../README.md#project-statistics)
(allí los números se mantienen actualizados automáticamente).

## Compilarlo tú mismo

Consulta [CONTRIBUTING.md](CONTRIBUTING.md#compilar). En resumen: `sh build.sh` con MinGW-w64.
