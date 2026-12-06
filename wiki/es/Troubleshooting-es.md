<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# Solución de problemas

<!-- languages -->
[English](Troubleshooting) · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · **Español** · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · [日本語](Troubleshooting-ja) · [Italiano](Troubleshooting-it) · [Polski](Troubleshooting-pl) · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

> [!NOTE]
> Esta traducción se hizo con ayuda de IA. El [original en inglés](Troubleshooting) es el que vale.

La mayoría de las respuestas están en el registro: clic con el botón derecho en el icono de la bandeja →
**Abrir archivo de registro**. Cada línea empieza con la hora, así que busca el momento en que ocurrió.

## No pasa nada cuando la pantalla vuelve

- ¿Está el icono y dice *Vigilando* al pasar el ratón por encima? *En pausa* significa que
  **Restaurar automáticamente** está desactivado.
- ¿Muestra el registro `Event: display changed` a esa hora? Si no, Windows no informó de ningún cambio.
  Prueba con **Restaurar distribución ahora**.
- El registro dice `Layout differs (attempt 3)` y después nada más: tres intentos no se mantuvieron, así que
  Display Warden espera al siguiente cambio de las pantallas conectadas. Las líneas `is:` y `should be:`
  muestran qué es diferente, y `SetDisplayConfig:` muestra lo que respondió Windows.

## «No están todas las pantallas»

Windows no ve una pantalla de la distribución guardada. Con un receptor AV de por medio, el receptor puede
necesitar unos segundos más que el televisor. Si la pantalla está realmente encendida y aun así falta, guarda
la distribución otra vez: puede que esté conectada a un puerto distinto al de antes.

## «No se pudo restaurar»

Busca la línea `SetDisplayConfig:` en el registro. Respuestas habituales:

| Número | Significado | Qué hacer |
|---|---|---|
| 87 | Windows no acepta la distribución tal como está | Guarda la distribución otra vez con todas las pantallas encendidas |
| 31 | El controlador gráfico la rechazó | Actualiza el controlador y vuelve a guardar |
| 5 | Acceso denegado | Ocurre en la pantalla de bloqueo o en una sesión de Escritorio remoto; se vuelve a intentar cuando regresas |

`A graphics card of the saved layout is not there` significa que la tarjeta gráfica se cambió o se movió a
otra ranura: guarda la distribución otra vez.

## La pantalla parpadea al restaurar la distribución

Es normal; lo mismo ocurre cuando cambias la distribución en la configuración de Windows. Ocurre una vez por
restauración, como máximo 3 veces seguidas.

## Windows SmartScreen o mi antivirus avisa sobre el exe

El exe no está firmado, así que Windows todavía no lo conoce. Comprueba la suma de comprobación SHA256 con la
del release (consulta SECURITY.md) y elige **Más información → Ejecutar de todas formas**.

## ¿Sigues atascado?

Abre un [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) con el formulario de informe
de errores y pega las líneas del registro.
