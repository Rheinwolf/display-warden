<!-- translation: SECURITY.md 81516e1f855e91f8 -->
# Política de seguridad

<!-- languages -->
[English](../../SECURITY.md) · [简体中文](../zh-Hans/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · **Español** · [العربية](../ar/SECURITY.md) · [Français](../fr/SECURITY.md) · [বাংলা](../bn/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [اردو](../ur/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [日本語](../ja/SECURITY.md) · [Italiano](../it/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Nederlands](../nl/SECURITY.md)
<!-- /languages -->

> [!NOTE]
> Esta traducción se hizo con ayuda de IA. El [original en inglés](../../SECURITY.md) es el que vale.

## Versiones compatibles

Solo el último release recibe correcciones.

| Versión | Compatible |
|---|---|
| 0.0.x | sí |
| anteriores | no, por favor actualiza |

## Informar de un problema

Por favor, informa de los problemas de seguridad **en privado**, no en un issue público: usa
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) en la
pestaña Security. Recibirás una respuesta lo antes posible; es un proyecto de aficionados, así que puede tardar unos días.

## Qué hace Display Warden en tu PC

Es un único exe que se ejecuta con tus permisos normales de usuario. Nunca pide permisos de administrador.

- Lee y establece la distribución de pantallas con las funciones de Windows `QueryDisplayConfig`,
  `SetDisplayConfig` y `DisplayConfigGetDeviceInfo`, las mismas que usa la configuración de pantalla de Windows.
- Escribe dos archivos en `%APPDATA%\DisplayWarden`: `layout.dat` (la distribución guardada) y `log.txt`
  (como máximo 1 MB; después empieza uno nuevo y conserva el último como `log.txt.old`).
- Guarda su configuración en `HKEY_CURRENT_USER\Software\DisplayWarden` y, solo si tú lo activas, una entrada
  de inicio automático en `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- **No hace conexiones de red** y no inicia otros programas, salvo que **Abrir archivo de registro** y
  **Abrir carpeta de datos** piden a Windows que abra el archivo o la carpeta con tu programa habitual.

## Cómo se protege

- **Sin DLL plantadas:** las DLL de Windows solo se cargan desde `System32`, nunca desde la carpeta en la que
  se descargó el exe.
- **La distribución guardada se comprueba antes de usarla:** `layout.dat` solo se lee si su tamaño, su versión
  y los tamaños de sus estructuras son exactamente los correctos, cada referencia interna apunta a un lugar
  válido y cada nombre tiene un final. Un archivo roto o plantado se ignora, nunca se usa a medias. Las
  pruebas de `tests/` le dan archivos rotos a propósito.
- **Ninguna distribución equivocada para tu hardware:** la distribución solo se envía a Windows cuando cada
  tarjeta gráfica que contiene se vuelve a encontrar por su ruta de dispositivo. Si no, Display Warden no hace
  nada y anota el motivo en el registro.
- **Sin bucle de parpadeo:** una distribución que no se mantiene se intenta como máximo 3 veces; después
  Display Warden espera hasta que cambien las pantallas conectadas.
- **Guardado seguro:** una distribución nueva se escribe en un archivo nuevo que después toma el nombre, así
  que un fallo durante el guardado nunca deja una distribución escrita a medias.
- **Compilación reforzada:** el exe se compila con ASLR (también de alta entropía), DEP, protección de pila y
  `_FORTIFY_SOURCE`, las advertencias cuentan como errores, y las GitHub Actions están fijadas a commits completos.

## El exe no está firmado

Firmar el código cuesta dinero cada año, así que el exe no está firmado y Windows SmartScreen puede avisarte.
Cada release indica la suma de comprobación SHA256 del exe y del zip, generada por GitHub Actions a partir del
código de este repositorio. Para comprobar tu descarga, en PowerShell:

```powershell
Get-FileHash .\DisplayWarden.exe -Algorithm SHA256
```

El resultado debe ser igual a la línea de `DisplayWarden.exe` del release.

## Qué contiene el registro

Horas, los nombres de tus pantallas (tal como las pantallas los comunican), las rutas de dispositivo de tus
tarjetas gráficas y la distribución en forma de números. Ningún nombre de usuario, ninguna ruta de carpetas,
nada sobre tus archivos o ventanas.
