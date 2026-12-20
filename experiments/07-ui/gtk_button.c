#include <gtk/gtk.h>
static void clicked(GtkButton *b,gpointer data){
    int *n=data;char text[64];g_snprintf(text,sizeof text,"Clicks: %d",++*n);
    gtk_button_set_label(b,text);
}
static void activate(GtkApplication *app,gpointer data){
    GtkWidget *win=gtk_application_window_new(app);
    GtkWidget *b=gtk_button_new_with_label("Clicks: 0");
    gtk_window_set_title(GTK_WINDOW(win),"GTK counter");
    gtk_window_set_default_size(GTK_WINDOW(win),320,200);
    gtk_widget_set_halign(b,GTK_ALIGN_CENTER);gtk_widget_set_valign(b,GTK_ALIGN_CENTER);
    gtk_window_set_child(GTK_WINDOW(win),b);
    g_signal_connect(b,"clicked",G_CALLBACK(clicked),data);
    gtk_window_present(GTK_WINDOW(win));
}
int main(int argc,char **argv){
    int n=0;GtkApplication *app=gtk_application_new("org.example.counter",G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app,"activate",G_CALLBACK(activate),&n);
    int r=g_application_run(G_APPLICATION(app),argc,argv);g_object_unref(app);return r;
}
