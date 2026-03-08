/*
Compilar:
	gcc `pkg-config --cflags gtk+-3.0` hello-world.c -o helloworldEXE `pkg-config --libs gtk+-3.0`
Ejecutar:
	./helloworldEXE
 */

#include <gtk/gtk.h>

/* Esta es una función callback. El argumento data no se usa
 * en este ejemplo. Más adelante se explican mejor los callbacks. */
void hello(GtkWidget *widget, gpointer data)
{
    g_print("Hello World\n");
}

gint delete_event(GtkWidget *widget,
                  GdkEvent *event,
                  gpointer data)
{
    /* Si se retorna FALSE en el manejador de señal "delete_event",
     * GTK emitirá la señal "destroy". Si se retorna TRUE significa
     * que no queremos que la ventana sea destruida.
     *
     * Esto es útil cuando se quiere mostrar un diálogo del tipo
     * "¿Seguro que quieres salir?".
     */

    g_print("delete event occurred\n");

    /* Cambia TRUE por FALSE y la ventana principal será destruida
     * cuando ocurra el evento "delete_event". */

    return TRUE;
}

/* Otro callback */
void destroy(GtkWidget *widget, gpointer data)
{
    gtk_main_quit();
}

int main(int argc, char *argv[])
{
    /* GtkWidget es el tipo de almacenamiento para los widgets */
    GtkWidget *window;
    GtkWidget *button;

    /* Esta función se llama en todas las aplicaciones GTK.
     * Los argumentos de línea de comandos son procesados aquí
     * y regresados a la aplicación. */
    gtk_init(&argc, &argv);

    /* Crear una nueva ventana */
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);

    /* Cuando la ventana recibe la señal "delete_event" */
    g_signal_connect(G_OBJECT(window), "delete_event",
                     G_CALLBACK(delete_event), NULL);

    /* Conectamos la señal "destroy" a su manejador */
    g_signal_connect(G_OBJECT(window), "destroy",
                     G_CALLBACK(destroy), NULL);

    /* Establece el ancho del borde de la ventana */
    gtk_container_set_border_width(GTK_CONTAINER(window), 10);

    /* Crea un nuevo botón con la etiqueta "Hello World" */
    button = gtk_button_new_with_label("Hello World");

    /* Cuando el botón recibe la señal "clicked" */
    g_signal_connect(G_OBJECT(button), "clicked",
                     G_CALLBACK(hello), NULL);

   /* Esto hará que la ventana se destruya llamando
     * a gtk_widget_destroy(window) cuando se presione el botón */
    g_signal_connect_swapped(G_OBJECT(button), "clicked",
                             G_CALLBACK(gtk_widget_destroy),
                             G_OBJECT(window));

    /* Coloca el botón dentro de la ventana */
    gtk_container_add(GTK_CONTAINER(window), button);

    /* Mostrar el botón */
    gtk_widget_show(button);

    /* Mostrar la ventana */
    gtk_widget_show(window);

    /* Todas las aplicaciones GTK deben tener gtk_main().
     * Aquí termina el control del programa y espera eventos
     * como clics del mouse o teclas presionadas. */
    gtk_main();

    return 0;
}


