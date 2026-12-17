# Библиотека классов и процедур для проектов на C++ Qt

## Использование

Создать в проекте субмодуль TAVQtLib, загрузить в него библиотеку как подмодуль git,
потом включить в pro файл строку

```
INCLUDEPATH += ../TAVQtLib/source
```

а также одну или несколько строк конкретной части библиотеки
(разбиты на части для минимизации подключаемых модулей)

```
include(../TAVQtLib/source/TAVQtUtils.pri)
include(../TAVQtLib/source/TAVQtNetwork.pri)
include(../TAVQtLib/source/TAVQtGUI.pri)
include(../TAVQtLib/source/TAVQtWin.pri)
```

* `TAVQtUtils` - различные классы и утилиты, не привязанные к модулям Qt, кроме QtCore
* `TAVQtNetwork` - сетевые классы вроде загрузчика файлов, требующие QtNetwork
* `TAVQtGUI` - графические классы и утилиты, требующие QtWidgets
* `TAVQtWin` - утилиты, специфичные для Windows
