/*
Compilar:
     gcc `pkg-config --cflags gtk+-3.0` hello.c -o helloEXE `pkg-config --libs gtk+-3.0`
Ejecutar:
    ./helloEXE
*/

#include <gtk/gtk.h>

int main (int argc,char *argv[]){
	GtkWidget *window; 
	gtk_init(&argc, &argv); 
	window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
	gtk_widget_show(window);
	gtk_main();
	return 0;
}

