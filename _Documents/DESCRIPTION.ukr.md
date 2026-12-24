# Елементи NeUIzmo

[English](DESCRIPTION.md) · **Українська**

Для чого потрібен кожен елемент. Як користуватися ним у коді, описано на початку його заголовка.

Часова шкала та редактори беруть кольори зі стилю. Таблиця стилю може змінити кожен з них в окремому блоці:

```
module curve_editor {
    point_border  #4080ff
}
```

Назви блоків: `sequencer`, `curve_editor`, `vector_editor` і `node_editor`. Їхні значення перелічено в
[Neuklear](https://github.com/PanGur25/Neuklear/blob/main/resource/styles/README.md#programs-and-modules) (англійською).

## Гізмо

Рухає, обертає й масштабує об'єкти: `winzigizmo_transform` або матрицю 4x4. Саме гізмо – це
[Winzigizmo](https://github.com/PanGur25/Winzigizmo), до Neuklear його під'єднує [nk_gizmo.h](../src/nk_gizmo.h).

![Рух, обертання, масштаб](../images/gizmo.png)

## Осі виду

Осі в кутку вигляду, як у Blender. Клік по кульці дивиться вздовж цієї осі, перетягування обертає камеру.
Частина прикладу: [view_axes.h](../example/camera/view_axes.h).

![Осі виду](../images/view_axes.png)

## Часова шкала

Смуги з першим і останнім кадром, які можна рухати й розтягувати, копіювання, криві всередині рядка.
[nk_sequencer.h](../libs/neuklear/modules/sequencer/nk_sequencer.h)

![Часова шкала](../images/sequencer.png)

## Редактор вузлів

Вузли з твоїми елементами всередині, з'єднані лініями, з масштабом і маленькою картою.
[nk_node_editor.h](../libs/neuklear/modules/node_editor/nk_node_editor.h)

![Редактор вузлів](../images/graph_editor.png)

## Векторний редактор

Редактор 2D-контурів: перо, точки й важелі, відкриті та замкнені контури, скасування дій.
[nk_vector_editor.h](../libs/neuklear/modules/vector_editor/nk_vector_editor.h)

![Векторний редактор](../images/vector_editor.png)

## Редактор кривих

Значення, що змінюються вздовж осі: криві сходинками, прямі або плавні.
[nk_curve_editor.h](../libs/neuklear/modules/curve_editor/nk_curve_editor.h)

![Редактор кривих](../images/curve_editor.png)

## Повзунок масштабу

Смуга прокрутки, кінці якої міняють, скільки видно.
[nk_zoom_slider.h](../libs/neuklear/modules/zoom_slider/nk_zoom_slider.h)

![Повзунок масштабу](../images/zoom_slider.png)
