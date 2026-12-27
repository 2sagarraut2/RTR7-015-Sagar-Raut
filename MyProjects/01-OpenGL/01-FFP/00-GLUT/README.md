cl.exe /c /EHsc /I C:\freeglut\include OGL.cpp
link.exe OGL.obj /LIBPATH:C:\freeglut\lib\x64 /SUBSYSTEM:CONSOLE

g++ OGL.cpp -o rtr_scene -framework GLUT -framework OpenGL
