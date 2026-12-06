<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# المساهمة

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · **العربية** · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> هذه الترجمة أُنجزت بمساعدة الذكاء الاصطناعي. [الأصل الإنجليزي](../../CONTRIBUTING.md) هو المرجع المعتمد.

شكرًا لرغبتك في المساعدة! Display Warden مشروع هواية صغير، لذا نرحّب بكل تقرير عن خطأ، وكل تصحيح لترجمة، وكل فكرة.

يُرجى الالتزام بـ[مدونة السلوك](CODE_OF_CONDUCT.md) في Issues والنقاشات وطلبات السحب (Pull requests).

## الإبلاغ عن الأخطاء

افتح [Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) بنموذج **Bug report** واذكر فيه:

- إصدار Display Warden (بجوار العنوان في النافذة، أو مرّر الماوس فوق أيقونة شريط المهام)،
- هل ثبّتّه ببرنامج الإعداد أم تستخدم `DisplayWarden-<version>-portable.exe` وحده،
- إصدار Windows وبطاقة الرسوميات لديك،
- شاشاتك وكيفية توصيلها (مثلًا «شاشة 4K عبر DisplayPort، وتلفاز عبر مستقبل AV بواسطة HDMI»)،
- ما فعلته، وما حدث، وما كنت تتوقعه؛ ولقطة الشاشة تفيد عندما يبدو شيء خاطئًا،
- الأسطر من ملف السجل (**فتح ملف السجل** في النافذة، أو انقر بزر الماوس الأيمن على الأيقونة ← **فتح ملف السجل**).

ما يصعب استخدامه أو يستحيل، مثلًا بلوحة المفاتيح أو بقارئ شاشة، يُرسَل بنموذج **Accessibility barrier** (الإبلاغ عن عائق)؛ انظر [ACCESSIBILITY.md](ACCESSIBILITY.md). يمكن ملء كل النماذج بلغتك.

> [!NOTE]
> يحتوي السجل على أسماء شاشاتك ومسارات جهاز بطاقة الرسوميات، ولا شيء شخصي. ومع ذلك ألقِ نظرة عليه قبل نشره.

مشكلات الأمان تُبلَّغ عبر الطريق الخاص في [SECURITY.md](SECURITY.md)، لا عبر Issue عام.

## الترجمات

يتحدث البرنامج بلغة Windows، مع الإنجليزية كلغة احتياطية. كل نصوصه في [`src/strings.c`](../../src/strings.c)، بكتلة لكل لغة، مع الإنجليزية أولًا كمرجع:

- أبقِ كل نص. النص المفقود يعود إلى الإنجليزية، ويفشل الفحص أدناه.
- أبقِ العناصر النائبة (`%s`) كما هي تمامًا وبالترتيب نفسه.
- أبقِ علامة `&` التي تحدد حرف القائمة، واختر حرفًا غير مكرر داخل القائمة.
- اكتب الحروف خارج ASCII على شكل رموز `\x` (`\x00e4` للحرف ä)، ليبقى الملف ASCII صرفًا. أي حرف أو رقم يأتي مباشرة بعد الرمز يجب أن يبدأ قطعة نص جديدة: `L"\x00e4" L"hle"`.
- استخدم الكلمات التي يستخدمها Windows نفسه في إعدادات العرض بلغتك.

### التوثيق

README وهذا الملف و[SECURITY.md](SECURITY.md) و[ACCESSIBILITY.md](ACCESSIBILITY.md) و[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) وصفحات الويكي في [`wiki/`](../../wiki) كلها مترجمة. صُنعت الترجمات بمساعدة الذكاء الاصطناعي، وتبقى الإنجليزية هي النسخة الأساسية. ترجمات الوثائق موجودة في [`translations/`](..)، مجلد لكل لغة، بنفس أسماء الملفات الإنجليزية. صفحات الويكي للغة ما موجودة في `wiki/<code>/` وتنتهي برمز اللغة، مثل `FAQ-de.md`.

- صحّح ترجمة بطلب سحب (Pull request) يغيّر هذا الملف فقط.
- أبقِ السطر الأول (`<!-- translation: ... -->`) وشريط اللغات والروابط كما هي.
- يحمل السطر الأول مجموعًا اختباريًا للنص الإنجليزي الذي صُنعت منه الترجمة. وعندما يتغير النص الإنجليزي يفشل الفحص أدناه إلى أن تلحق به كل الترجمات، فلا يمكنها أن تتخلف. إذا غيّرت وثيقة إنجليزية فاذكر ذلك في طلب السحب؛ ولا يلزمك ترجمتها بنفسك.
- يجوز كتابة Issues والنقاشات وطلبات السحب بلغتك.

## الشيفرة

البرنامج كله C صرف مع واجهة Windows البرمجية، بلا أطر عمل ولا مكتبات أخرى. تُرسم النوافذ بـ GDI+، وهي جزء من Windows:

| الملف | ما فيه |
|---|---|
| [`src/topology.c`](../../src/topology.c) | الترتيب كبيانات: المقارنة، والوصف، وفحص أي الشاشات موجودة، والحفظ في ملف والقراءة منه، والشاشات كخريطة صغيرة للنافذة. بلا استدعاءات لـ Windows، لذا يمكن اختباره في أي مكان. |
| [`src/display.c`](../../src/display.c) | التحدث مع Windows: `QueryDisplayConfig` و`SetDisplayConfig` و`DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](../../src/main.c) | أيقونة شريط المهام، والقائمة، والأحداث (`WM_DISPLAYCHANGE`، ووصول الشاشة وإزالتها، والاستئناف، وفتح القفل)، والسجل، والإعدادات. |
| [`src/window.c`](../../src/window.c) | نافذة Display Warden: تعرض ما يسلّمه لها `main.c` وتخبر `main.c` بما جرى النقر عليه. |
| [`src/setup.c`](../../src/setup.c) | برنامج الإعداد وإلغاء التثبيت (`DisplayWarden-setup.exe`، الذي يحمل `DisplayWarden.exe` بداخله، انظر [`res/setup.rc`](../../res/setup.rc)). |
| [`src/ui.c`](../../src/ui.c) | المظهر الذي تشترك فيه النافذتان: الألوان والخطوط والأزرار والمفاتيح المرسومة فوق عناصر تحكم حقيقية في Windows، والتحجيم، والاتجاه من اليمين إلى اليسار. |
| [`src/strings.c`](../../src/strings.c) | كل نصوص البرنامج وبرنامج الإعداد، لكل لغة. |
| [`tests/test_topology.c`](../../tests/test_topology.c) | اختبارات لـ `topology.c` بترتيبات مُختلَقة. |
| [`tests/preview.c`](../../tests/preview.c) | يرسم النافذتين في كل حالاتهما كصور (`build/preview.exe <folder> [scale]`)، بلا تثبيت أي شيء. |

قواعد مهمة:

- **المنطق الصرف مكانه `topology.c`**، ليمكن اختباره بلا شاشات حقيقية.
- **لا وصول إلى الشبكة، ولا برامج جديدة، ولا صلاحيات مسؤول.** أي شيء غير ذلك يحتاج إلى سبب وجيه جدًا وتحديثًا لقسم الخصوصية في README وSECURITY.md.
- **لا ترسل إلى Windows ترتيبًا لا يناسب العتاد.** وعند الشك لا تفعل شيئًا واكتب السبب في السجل.
- تعليقات الشيفرة وأسطر السجل ورسائل commit والوثائق **بالإنجليزية**. ملفات المصدر ASCII صرف.

### البناء

باستخدام [MinGW-w64](https://www.mingw-w64.org/)، على Linux (`sudo apt install gcc-mingw-w64-x86-64`) أو على Windows في صدفة MinGW64 من [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-x86_64-gcc`) أو بـ [WinLibs](https://winlibs.com/) (ومجلد `bin` فيه ضمن `PATH`، مثلًا في Git Bash):

```sh
sh build.sh
```

يبني هذا `build/DisplayWarden.exe`، ثم `build/DisplayWarden-setup.exe` وبداخله ذلك البرنامج، و`build/test_topology.exe` و`build/preview.exe`. التحذيرات تُعدّ أخطاء. وتُبنى الإصدارات بالطريقة نفسها بواسطة GitHub Actions.

### الاختبار

كل الفحوص، في مجلد المستودع:

```sh
python3 .github/check.py      # المستودع، والإصدارات، والنصوص، والترجمات
sh tests/run.sh               # اختبارات المنطق مع AddressSanitizer (Linux أو macOS)
build/test_topology.exe       # الاختبارات نفسها على Windows، بعد build.sh
build/preview.exe pictures    # النافذتان في كل الحالات كملفات PNG، لمعاينة تغيير في التصميم
build/preview.exe --live      # النوافذ الحقيقية، التي يرسمها Windows، يجب أن تبدو مثل هذه الصور
```

ينتهي `check.py` بعبارة "All good" أو يذكر ما فشل. ويعيد `python3 .github/check.py --fix-bars` كتابة أشرطة اللغات عند إضافة لغة. يشغّل GitHub كل ذلك عند كل push وكل Pull request (انظر [`.github/workflows/check.yml`](../../.github/workflows/check.yml))، واختبارات Windows على جهاز Windows حقيقي. وهناك يثبّت GitHub أيضًا برنامج الإعداد بصمت، ويفحص كل ملف وكل قيمة في السجل وكل اختصار، ثم يزيله من جديد، ويقارن النوافذ الحقيقية بالصور، ويحتفظ بكل الصور أسبوعًا (artifact باسم `pictures`).

ما لا تستطيعه الاختبارات التلقائية هو إطفاء شاشات حقيقية وتشغيلها. لذا عند تغيير في `display.c` أو `main.c` اذكر في طلب السحب الشاشات التي جرّبته معها. ولتغيير في النافذة أو في برنامج الإعداد، يُرجى إجراء الفحوص الواردة في [ACCESSIBILITY.md](ACCESSIBILITY.md).

### الإصدارات

كل commit على `main` هو إصدار جديد، وكل إصدار يحصل على كل ما يلي تلقائيًا من GitHub Actions ([`release.yml`](../../.github/workflows/release.yml)):

- **Release:** تُشغَّل الفحوص، وتُبنى البرامج، وتُنشأ العلامة `vX.Y.Z` والإصدار مع قسم ذلك الإصدار من `CHANGELOG.md` كملاحظات، مع `DisplayWarden-X.Y.Z-setup.exe` و`DisplayWarden-X.Y.Z-portable.exe` ومجاميعهما الاختبارية SHA256. غياب قسم في سجل التغييرات يُفشل الإصدار.
- **Package:** الإصدار X.Y.Z من حزمة npm `@rheinwolf/display-warden` على GitHub Packages، مع مصدر تلك العلامة وملف exe وبرنامج الإعداد من إصدارها. الإصدارات الناقصة هناك تُضاف، ولا يُزال شيء أبدًا.
- **Deployment:** تشغيل الإصدار هو نشر (deployment) إلى البيئة `release`، مرتبط بصفحة الإصدار، فتعرض قائمة *Deployments* في المستودع كل إصدار.
- **Project entry:** يصل طلب السحب إلى مشروع GitHub *Display Warden* بواسطة سير العمل المضمَّن في المشروع *Auto-add to project*.

يُبقي Dependabot إجراءات GitHub محدَّثة.

كل إصدار يغيّر رقم الإصدار في كل هذه الأماكن، ويتأكد `check.py` من تطابقها:

- `src/version.h` (أربعة أسطر)
- السطر `**Version x.y.z**` في `README.md` وفي `translations/*/README.md`
- الإصدار المدعوم في جدول `SECURITY.md` وترجماته
- إدخال جديد في أعلى `CHANGELOG.md`

ولأن كل طلب سحب مدمج هو إصدار، يفشل فحص طلب السحب ما دام إصداره ليس أعلى من الإصدار الموجود على `main`. إذا لم تكن متأكدًا من الرقم، فاتركه: يضبطه المشرف قبل الدمج.

## Pull requests

اجعلها صغيرة ومركّزة على أمر واحد، واشرح ما تغيّر ولماذا، واملأ قائمة المراجعة في القالب.

كل تغيير، حتى تغييرات المشرف، يدخل `main` عبر طلب سحب (Pull request) على شكل commit واحد بالضبط، وكل طلب سحب مدمج يصبح إصدارًا برقم إصدار خاص به.

بمساهمتك توافق على نشر عملك بموجب [ترخيص MIT](../../LICENSE) للمشروع، وتلتزم بـ[مدونة السلوك](CODE_OF_CONDUCT.md).
