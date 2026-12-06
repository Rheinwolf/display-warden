<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# Accesibilidad

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · **Español** · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Esta traducción se hizo con ayuda de IA. El [original en inglés](../../ACCESSIBILITY.md) es el que vale.

Display Warden debería poder ser usado por el mayor número posible de personas. Esta página describe qué
admite hoy, cuáles son sus límites conocidos y cómo informar de una barrera.

## Qué hace

- **El menú y las notificaciones propios de Windows:** el menú de la bandeja y los mensajes son controles
  estándar de Windows, así que lectores de pantalla como Narrador o NVDA los leen, y siguen el tamaño de
  texto y los temas de contraste de Windows. (El menú se mantiene claro en el modo oscuro, como muchos menús
  clásicos de Windows.)
- **Teclado:** cada entrada del menú tiene una letra subrayada. Para llegar al icono sin ratón, pulsa
  **Win + B**, elige el icono con las teclas de flecha (abre los iconos ocultos con **Intro** si hace falta) y
  pulsa **Intro**, **Mayús + F10** o la tecla de menú.
- **Texto, no solo símbolos:** el menú dice con palabras lo que está guardado («Guardado: Monitor = TV
  (duplicado)»), y una marca de verificación junto a una entrada también se lee en voz alta como «activado».
- **Sin presión de tiempo:** nada requiere una reacción rápida. Los mensajes desaparecen solos, pero lo que
  Display Warden hizo también queda escrito en el archivo de registro.
- **Menos sorpresas:** con **Mostrar notificaciones** desactivado, Display Warden trabaja en silencio y solo
  avisa cuando algo sale mal.
- **Línea de comandos:** `--save` y `--restore` se pueden poner en un acceso directo, un atajo de teclado o
  una tecla de macro, así que el icono de la bandeja no hace falta en absoluto.
- **Idiomas:** el programa sigue el idioma de pantalla de Windows; `--lang` elige otro.

## Límites conocidos

- El icono de la bandeja es pequeño y solo muestra una imagen; pasa el ratón por encima para ver su nombre y estado.
- Al restaurar una distribución, las pantallas se quedan en negro un momento, como con cualquier cambio en la
  configuración de pantalla. No se puede evitar; desactiva **Restaurar automáticamente** si te molesta y usa
  **Restaurar distribución ahora** cuando te convenga.

## Informar de una barrera

Si algo te resulta difícil o imposible de usar, abre por favor un
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) y describe lo que intentaste y qué
tecnología de apoyo usas. Los informes de accesibilidad se tratan como errores.
