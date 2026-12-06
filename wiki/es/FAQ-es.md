<!-- translation: FAQ.md a1041899bc1b3f73 -->
# Preguntas frecuentes

<!-- languages -->
[English](FAQ) · [简体中文](FAQ-zh-Hans) · [हिन्दी](FAQ-hi) · **Español** · [العربية](FAQ-ar) · [Français](FAQ-fr) · [বাংলা](FAQ-bn) · [Português](FAQ-pt) · [Русский](FAQ-ru) · [Bahasa Indonesia](FAQ-id) · [اردو](FAQ-ur) · [Deutsch](FAQ-de) · [日本語](FAQ-ja) · [Italiano](FAQ-it) · [Polski](FAQ-pl) · [Nederlands](FAQ-nl)
<!-- /languages -->

> [!NOTE]
> Esta traducción se hizo con ayuda de IA. El [original en inglés](FAQ) es el que vale.

## ¿Por qué Display Warden no puede impedir de entrada que Windows reorganice todo?

Porque la pantalla le dice a Windows que ya no está. Una pantalla apagada deja de enviar su señal de
*hot-plug* (en HDMI es un solo pin, el pin 19), y para Windows eso se ve exactamente igual que desenchufar el
cable. No existe ningún ajuste de Windows ni clave del registro para ignorarlo. Lo que ayuda es mantener viva
la señal: desactivar *Deep Sleep* o algo parecido en el menú de la propia pantalla, o usar un emulador de
EDID. Consulta la sección «Sin ningún software» del README.

## Una de mis pantallas se puede apagar sin problemas y otra no. ¿Por qué?

Las pantallas se diferencian en lo «apagadas» que están de verdad. Algunas mantienen su electrónica despierta
y siguen siendo visibles para Windows; otras desaparecen por completo. Un monitor detrás de un receptor AV
incluso puede seguir siendo visible cuando está apagado, porque el receptor responde por él.

## ¿Cambia mi distribución mientras una pantalla está apagada?

No. Mientras falte una pantalla de la distribución guardada, Display Warden espera y no cambia nada. La
organización propia de Windows se mantiene hasta que la pantalla vuelve.

## Cambié mi distribución a propósito y Display Warden la devolvió a como estaba.

Para eso está: no puede saber si el cambio lo hiciste tú o Windows. Pero te lo dice en una notificación.
Haz clic en ella y **Mantener mi cambio** vuelve a aplicar tu cambio y lo guarda. Para varios cambios
seguidos, elige **Pausar**, configúralo todo y luego **Guardar nueva distribución**. También puedes guardar
la nueva distribución desde el menú (clic con el botón derecho → **Guardar distribución actual**) o
desactivar **Restaurar automáticamente** durante un rato.
La misma oferta aparece cuando Display Warden se inicia y encuentra una distribución que cambiaste mientras
no estaba en marcha.

## ¿Puedo tener distribuciones distintas, por ejemplo una para jugar en el televisor?

Todavía no; es una buena idea para una versión futura. Mientras tanto: `DisplayWarden.exe --save` y
`--restore` en accesos directos, o una segunda herramienta como DisplayMagician para perfiles por juego.

## ¿Necesita permisos de administrador o internet?

No y no.

## ¿Funciona con gráficos AMD e Intel, no solo con NVIDIA?

Solo usa las funciones de pantalla del propio Windows, que funcionan igual con cualquier tarjeta gráfica.
Hasta ahora se ha probado sobre todo con NVIDIA.

## ¿Ralentiza mi PC o mis juegos?

No. Duerme hasta que Windows informa de un cambio en la pantalla y, como red de seguridad, mira la
distribución una vez cada 15 segundos, lo que lleva una fracción de milisegundo.
