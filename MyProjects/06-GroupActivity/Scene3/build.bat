del OGL.exe
del ".\\bin\\*.obj"
del ".\\bin\\OGL.res"

:: 1. Compile all source files (creates OGL.obj and ImGui .obj files)
cl.exe /Fo".\\bin\\" /FC /c /EHsc OGL.cpp  imgui/*.cpp ../ObjectsDrawing/OldCar.cpp

:: 2. Compile resources
rc.exe /Fo".\\bin\\OGL.res" OGL.rc

:: 3. Link everything together (Added ImGui .obj files & OpenGL libs)
link.exe ./bin/*.obj ./bin/OGL.res user32.lib GDI32.lib opengl32.lib glu32.lib /SUBSYSTEM:WINDOWS /OUT:OGL.exe

OGL.exe