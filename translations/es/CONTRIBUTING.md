<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# Colaborar

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · **Español** · [العربية](../ar/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> Esta traducción se hizo con ayuda de IA. El [original en inglés](../../CONTRIBUTING.md) es el que vale.

¡Gracias por querer ayudar! Display Warden es un pequeño proyecto de aficionados, así que cualquier informe
de error, corrección de traducción e idea es bienvenido.

Por favor, respeta el [Código de conducta](CODE_OF_CONDUCT.md) en issues, discusiones y pull requests.

## Informar de errores

Abre un [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) con el formulario
**Bug report** e incluye:

- la versión de Display Warden (junto al título en la ventana, o pasa el ratón por el icono de la bandeja),
- si lo instalaste con el instalador o usas `DisplayWarden-<version>-portable.exe` por su cuenta,
- tu versión de Windows y tu tarjeta gráfica,
- tus pantallas y cómo están conectadas (por ejemplo, «monitor 4K por DisplayPort, televisor mediante un receptor AV por HDMI»),
- lo que hiciste, lo que pasó y lo que esperabas; una captura de pantalla ayuda cuando algo se ve mal,
- las líneas del archivo de registro (**Abrir archivo de registro** en la ventana, o clic con el botón derecho en el icono → **Abrir archivo de registro**).

Algo que resulte difícil o imposible de usar, por ejemplo con el teclado o con un lector de pantalla, va en el
formulario **Accessibility barrier** (informar de una barrera); consulta [ACCESSIBILITY.md](ACCESSIBILITY.md).
Todos los formularios se pueden rellenar en tu propio idioma.

> [!NOTE]
> El registro contiene los nombres de tus pantallas y las rutas de dispositivo de tu tarjeta gráfica, nada
> personal. Aun así, échale un vistazo antes de publicarlo.

Los problemas de seguridad se comunican por la vía privada de [SECURITY.md](SECURITY.md), no en un issue público.

## Traducciones

El programa habla el idioma de Windows, con el inglés como alternativa. Todos sus textos están en
[`src/strings.c`](../../src/strings.c), un bloque por idioma, con el inglés primero como referencia:

- Conserva todos los textos. Si falta uno, se usa el inglés y la comprobación de abajo falla.
- Conserva los marcadores de posición (`%s`) exactamente como están, en el mismo orden.
- Conserva el `&` que marca la letra del menú y elige una letra que no se repita dentro del menú.
- Escribe las letras fuera de ASCII como secuencias `\x` (`\x00e4` para ä), para que el archivo siga siendo
  ASCII puro. Una letra o un dígito justo después de una secuencia debe empezar un nuevo fragmento de
  cadena: `L"\x00e4" L"hle"`.
- Usa las palabras que el propio Windows emplea en su configuración de pantalla en tu idioma.

### La documentación

El README, este archivo, [SECURITY.md](SECURITY.md), [ACCESSIBILITY.md](ACCESSIBILITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) y las páginas del wiki en [`wiki/`](../../wiki) están traducidos. Las
traducciones se hicieron con ayuda de IA, y el inglés sigue siendo la versión principal. Las traducciones de
los documentos están en [`translations/`](..), una carpeta por idioma, con los mismos nombres de archivo que
en inglés. Las páginas del wiki de un idioma están en `wiki/<code>/` y terminan con su código, por ejemplo
`FAQ-de.md`.

- Corrige una traducción con un pull request que cambie solo ese archivo.
- Deja la primera línea (`<!-- translation: ... -->`), la barra de idiomas y los enlaces tal como están.
- La primera línea contiene una suma de comprobación del texto en inglés a partir del cual se hizo la
  traducción. Cuando cambia el texto en inglés, la comprobación de abajo falla hasta que todas las
  traducciones se actualizan, así que no pueden quedarse atrás. Si cambias un documento en inglés,
  indícalo en tu pull request; no tienes que traducirlo tú.
- Los issues, discusiones y pull requests pueden escribirse en tu propio idioma.

## Código

Todo el programa es C puro con la API de Windows, sin frameworks y sin otras bibliotecas. Las ventanas se
dibujan con GDI+, que forma parte de Windows:

| Archivo | Qué contiene |
|---|---|
| [`src/topology.c`](../../src/topology.c) | La distribución como datos: comparar, describir, comprobar qué pantallas están, guardar en un archivo y volver a leer, y las pantallas como un pequeño mapa para la ventana. Sin llamadas a Windows, así que se puede probar en cualquier sitio. |
| [`src/display.c`](../../src/display.c) | La conversación con Windows: `QueryDisplayConfig`, `SetDisplayConfig`, `DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](../../src/main.c) | El icono de la bandeja, el menú, los eventos (`WM_DISPLAYCHANGE`, llegada y retirada de monitores, reanudación, desbloqueo), el registro, la configuración. |
| [`src/window.c`](../../src/window.c) | La ventana de Display Warden: muestra lo que le pasa `main.c` y le dice a `main.c` en qué se hizo clic. |
| [`src/setup.c`](../../src/setup.c) | El instalador y desinstalador (`DisplayWarden-setup.exe`, que lleva `DisplayWarden.exe` dentro; consulta [`res/setup.rc`](../../res/setup.rc)). |
| [`src/ui.c`](../../src/ui.c) | El aspecto que comparten las dos ventanas: colores, fuentes, los botones e interruptores dibujados sobre controles reales de Windows, escalado, de derecha a izquierda. |
| [`src/strings.c`](../../src/strings.c) | Todos los textos del programa y del instalador, por idioma. |
| [`tests/test_topology.c`](../../tests/test_topology.c) | Pruebas de `topology.c` con distribuciones inventadas. |
| [`tests/preview.c`](../../tests/preview.c) | Dibuja las dos ventanas en todos sus estados como imágenes (`build/preview.exe <carpeta> [escala]`), sin instalar nada. |

Reglas importantes:

- **La lógica pura va en `topology.c`**, para poder probarla sin pantallas reales.
- **Sin acceso a la red, sin programas nuevos, sin permisos de administrador.** Cualquier otra cosa necesita
  un muy buen motivo y una actualización de la sección de privacidad del README y de SECURITY.md.
- **Nunca envíes a Windows una distribución que no encaje con el hardware.** Ante la duda, no hagas nada y
  anota el motivo en el registro.
- Los comentarios del código, las líneas del registro, los mensajes de commit y la documentación están en **inglés**. Los archivos fuente son ASCII puro.

### Compilar

Con [MinGW-w64](https://www.mingw-w64.org/), en Linux (`sudo apt install gcc-mingw-w64-x86-64`) o en
Windows en una consola MinGW64 de [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-x86_64-gcc`) o con
[WinLibs](https://winlibs.com/) (su carpeta `bin` en el `PATH`, por ejemplo en Git Bash):

```sh
sh build.sh
```

Esto compila `build/DisplayWarden.exe`, después `build/DisplayWarden-setup.exe` con ese programa dentro,
`build/test_topology.exe` y `build/preview.exe`. Las advertencias cuentan como errores. Los releases se
compilan de la misma manera con GitHub Actions.

### Pruebas

Todas las comprobaciones, en la carpeta del repositorio:

```sh
python3 .github/check.py      # repository, versions, texts, translations
sh tests/run.sh               # logic tests with AddressSanitizer (Linux or macOS)
build/test_topology.exe       # the same tests on Windows, after build.sh
build/preview.exe pictures    # both windows in all states as PNG files, to look at a design change
build/preview.exe --live      # the real windows, painted by Windows, must look like those pictures
```

`check.py` termina con «All good» o indica lo que falló. `python3 .github/check.py --fix-bars` reescribe
las barras de idiomas cuando se añadió un idioma. GitHub ejecuta todas en cada push y pull request
(consulta [`.github/workflows/check.yml`](../../.github/workflows/check.yml)), las pruebas de Windows en una
máquina Windows de verdad. Allí GitHub también instala el instalador en silencio, comprueba cada archivo,
valor del registro y acceso directo, lo desinstala de nuevo, compara las ventanas reales con las imágenes y guarda todas las imágenes durante una
semana (artefacto `pictures`).

Lo que las pruebas automáticas no pueden hacer es apagar y encender pantallas reales. Por eso, en un cambio
en `display.c` o `main.c`, indica en el pull request con qué pantallas lo probaste. Para un cambio en la
ventana o en el instalador, haz por favor las comprobaciones de [ACCESSIBILITY.md](ACCESSIBILITY.md).

### Versiones

Cada commit en `main` es una versión nueva, y cada versión recibe todo esto automáticamente de GitHub
Actions ([`release.yml`](../../.github/workflows/release.yml)):

- **Release:** se ejecutan las comprobaciones, se compilan los programas, se crean la etiqueta `vX.Y.Z` y el release
  con la sección de esa versión de `CHANGELOG.md` como notas, con
  `DisplayWarden-X.Y.Z-setup.exe`, `DisplayWarden-X.Y.Z-portable.exe` y sus sumas de comprobación SHA256.
  Si falta la sección del changelog, el release falla.
- **Package:** la versión X.Y.Z del paquete npm `@rheinwolf/display-warden` en GitHub Packages, con el código
  fuente de esa etiqueta y el exe y el instalador de su release. Las versiones que faltan allí se añaden; nunca se elimina
  nada.
- **Deployment:** la ejecución del release es un deployment en el entorno `release`, enlazado a la página del
  release, así que la lista *Deployments* del repositorio muestra cada versión.
- **Entrada en el proyecto:** el pull request llega al proyecto de GitHub *Display Warden* mediante el flujo
  integrado del proyecto *Auto-add to project*.

Dependabot mantiene actualizadas las GitHub Actions.

Cada release cambia la versión en todos estos sitios, y `check.py` se asegura de que coincidan:

- `src/version.h` (cuatro líneas)
- la línea `**Version x.y.z**` en `README.md` y en `translations/*/README.md`
- la versión compatible en la tabla de `SECURITY.md` y sus traducciones
- una entrada nueva al principio de `CHANGELOG.md`

Como cada pull request fusionado es un release, la comprobación de un pull request falla mientras su versión
no sea superior a la que hay en `main`. Si no estás seguro de qué número poner, déjalo: el responsable del
proyecto lo fija antes de fusionar.

## Pull requests

Mantenlos pequeños y centrados en una sola cosa, describe qué cambió y por qué, y rellena la lista de
comprobación de la plantilla.

Todo cambio, también los del responsable del proyecto, entra en `main` mediante un pull request como un único
commit, y cada pull request fusionado se convierte en un release con su propio número de versión.

Al contribuir, aceptas que tu trabajo se publique bajo la [licencia MIT](../../LICENSE) del proyecto y
respetas el [Código de conducta](CODE_OF_CONDUCT.md).
