<!-- translation: ACCESSIBILITY.md aa57179b2ffeab7f -->
# Accesibilidad

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · **Español** · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Esta traducción se hizo con ayuda de IA. El [original en inglés](../../ACCESSIBILITY.md) es el que vale.

Display Warden debería poder ser usado por el mayor número posible de personas. Esta página describe qué
admite hoy, cuáles son sus límites conocidos y cómo informar de una barrera.

## Qué hace

- **La ventana y el instalador funcionan con el teclado:** **Tab** y **Mayús + Tab** recorren todos los
  botones, interruptores y enlaces en un orden fijo, **Espacio** o **Intro** pulsa o cambia, **Alt** más la
  letra subrayada funciona como en cualquier cuadro de diálogo de Windows, y **Esc** cierra. Un marco color
  latón muestra dónde estás en cuanto usas el teclado.
- **Lectores de pantalla:** los botones, interruptores y textos de la ventana y del instalador son controles
  reales de Windows bajo su dibujo, así que Narrador o NVDA leen sus nombres, si un interruptor está activado
  o desactivado, y el texto del estado.
- **El menú y las notificaciones propios de Windows:** el menú de la bandeja y los mensajes son controles
  estándar de Windows, así que los lectores de pantalla los leen, y siguen el tamaño de texto y los temas de
  contraste de Windows. (El menú del icono se mantiene claro en el modo oscuro, como muchos menús clásicos de
  Windows.)
- **Llegar al icono:** pulsa **Win + B**, elige el icono con las teclas de flecha (abre los iconos ocultos
  con **Intro** si hace falta); después **Intro** abre la ventana, y **Mayús + F10** o la tecla de menú, el
  menú. Cada entrada del menú tiene una letra subrayada.
- **Texto, no solo color:** el estado en la ventana siempre tiene un encabezado con palabras («Esperando una
  pantalla»); el color de su distintivo solo lo repite. El menú dice con palabras lo que está guardado
  («Guardado: Monitor = TV (duplicado)»), y una marca de verificación también se lee en voz alta como «activado».
- **Nítido a cualquier tamaño:** la ventana y el instalador siguen el escalado de cada monitor (del 100 % al
  300 % y más) y se mantienen nítidos al moverlos a un monitor con otro escalado.
- **De derecha a izquierda:** en árabe y urdu la ventana y el instalador se muestran en espejo, como hace Windows.
- **Sin movimiento si no lo quieres:** con **Efectos de animación** desactivados en la configuración de
  Windows (Accesibilidad → Efectos visuales), la ventana aparece sin fundido.
- **Sin presión de tiempo:** nada requiere una reacción rápida. Los mensajes desaparecen solos, pero lo que
  Display Warden hizo también queda escrito en el archivo de registro.
- **Menos sorpresas:** con **Mostrar notificaciones** desactivado, Display Warden trabaja en silencio y solo
  avisa cuando algo sale mal.
- **Línea de comandos:** `--save` y `--restore` se pueden poner en un acceso directo, un atajo de teclado o
  una tecla de macro, así que el icono de la bandeja no hace falta en absoluto.
- **Idiomas:** el programa sigue el idioma de pantalla de Windows; el menú de idioma de la ventana o `--lang`
  elige otro.
- **Instalar sin ventana:** `DisplayWarden-setup.exe --quiet` instala con la configuración predeterminada y
  `uninstall.exe --uninstall --quiet` lo quita (consulta el README).

## Límites conocidos

- La ventana y el instalador tienen sus propios colores oscuros: **no** cambian a un tema de contraste de
  Windows, y su texto crece con el escalado del monitor, pero no con el ajuste aparte **Tamaño del texto** de
  Windows. El menú de la bandeja y los mensajes hacen ambas cosas, y todo lo que hace la ventana se puede
  hacer también allí, salvo elegir el idioma (para eso existe `--lang`).
- El icono de la bandeja es pequeño y solo muestra una imagen; pasa el ratón por encima para ver su nombre y estado.
- Al restaurar una distribución, las pantallas se quedan en negro un momento, como con cualquier cambio en la
  configuración de pantalla. No se puede evitar; desactiva **Restaurar automáticamente** si te molesta y usa
  **Restaurar distribución ahora** cuando te convenga.

## Informar de una barrera

Si algo te resulta difícil o imposible de usar, abre por favor un
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) y describe lo que intentaste y qué
tecnología de apoyo usas. Los informes de accesibilidad se tratan como errores.
