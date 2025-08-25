from os.path import join

venv = "C:/Users/moham/Desktop/venv"
qt_path = "C:/Qt/6.9.1"
typesystems_path = join(venv, "Lib/site-packages/PySide6/typesystems")

includes = [
    # Required for all
    ".",
    join(venv, "include"), # For python.h
    join(venv, "Lib/site-packages/shiboken6_generator/include"), # For shiboken.h, sbk_python.h, ....

    # PySide-Qt includes
    join(venv, "Lib/site-packages/PySide6/include"),
    join(venv, "Lib/site-packages/PySide6/include/QtOpenGLWidgets"),
    join(venv, "Lib/site-packages/PySide6/include/QtOpenGL"),
    join(venv, "Lib/site-packages/PySide6/include/QtWidgets"),
    join(venv, "Lib/site-packages/PySide6/include/QtCore"),
    join(venv, "Lib/site-packages/PySide6/include/QtGui"),

    # Qt includes
    join(qt_path, "msvc2022_64/include/"),

    # Additional includes
    "C:/Users/moham/Documents/Libs", # For glm, simdjson
    "C:/Users/moham/Documents/Libs/freetype/include" # For freetype
]

libs = [
    join(qt_path, "msvc2022_64/lib"),
    join(qt_path, "libs"),
    join(qt_path, "Lib/site-packages/shiboken6"),
    join(qt_path, "Lib/site-packages/PySide6")
]

shiboken_cmd_args = [
    "--enable-parent-ctor-heuristic",
    "--enable-return-value-heuristic",
    "--use-isnull-as-nb_nonzero",
    "--output-directory=shiboken_wrappers",
    "--avoid-protected-hack",
    f"--typesystem-paths={typesystems_path}",
    "--enable-pyside-extensions"
]

for _include in includes:
    shiboken_cmd_args.append(f'-I"{_include.replace("\\", "/")}"')

shiboken_src_files = [
    "shiboken_wrappers/bindings.h", "shiboken_wrappers/bindings.xml"
]

shiboken_cmd_args += shiboken_src_files

print(f"Shiboken bindings generator\n\nshiboken6 {" ".join([_arg for _arg in shiboken_cmd_args])}")