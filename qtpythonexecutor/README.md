# Библиотека вызовов скриптов Python для C++ Qt

## Установка в проект

Создать в проекте субмодуль QtPythonExecutor, загрузить в него библиотеку как подмодуль git,
потом включить в pro файл строки

```
INCLUDEPATH += ../QtPythonExecutor/source
include(../QtPythonExecutor/source/QtPythonExecutor.pri)
```

Далее в каталог `QtPythonExecutor/source/lib` нужно скопировать
файлы `python3.lib` и `python38.lib` из 32-битной версии Python,
в каталог `QtPythonExecutor/source/include` скопировать все содержимое
каталога include из Python, а в бинарный каталог сборки всего проекта -
файлы `python3.dll`, `python38.dll` и `python38.zip`, а также, при
необходимости - файл `vcruntime140.dll`. Файлы dll и zip берутся из архива
внедряемого Python, lib и include - из основной установки Python.

## Пример использования

Скрипт Python `script.py`

```python
def multiply(a,b):
    print("Will compute", a, "times", b)
    c = 0
    for i in range(0, a):
        c = c + b
    return c

```
Использование в коде С++ Qt (без проверок ошибок)

```c++
QPythonExecutor executor ;
executor.initPython() ;
executor.loadModule("script") ;
executor.clearParams() ;
executor.addParamInt(5) ;
executor.addParamInt(7) ;
executor.execFunctionWithParams("multiply") ;
int r = executor.getFuncResultAsInt() ;
executor.unloadModule() ;

```

Работа проверена на Python 3.8 и Qt 5.14.1
