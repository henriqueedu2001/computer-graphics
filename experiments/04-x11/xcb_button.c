#include <xcb/xcb.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
int main(void){
    int screen; xcb_connection_t *c=xcb_connect(NULL,&screen);
    if(xcb_connection_has_error(c)){xcb_disconnect(c);return 1;}
    xcb_screen_iterator_t it=xcb_setup_roots_iterator(xcb_get_setup(c));
    for(int i=0;i<screen;i++)xcb_screen_next(&it);
    xcb_screen_t *s=it.data;
    xcb_window_t w=xcb_generate_id(c);xcb_gcontext_t gc=xcb_generate_id(c);
    uint32_t val[]={s->white_pixel,XCB_EVENT_MASK_EXPOSURE|XCB_EVENT_MASK_BUTTON_PRESS|XCB_EVENT_MASK_KEY_PRESS};
    xcb_create_window(c,XCB_COPY_FROM_PARENT,w,s->root,0,0,320,200,0,
        XCB_WINDOW_CLASS_INPUT_OUTPUT,s->root_visual,XCB_CW_BACK_PIXEL|XCB_CW_EVENT_MASK,val);
    const char name[]="WM_DELETE_WINDOW",proto[]="WM_PROTOCOLS";
    xcb_intern_atom_reply_t *a=xcb_intern_atom_reply(c,xcb_intern_atom(c,0,sizeof name-1,name),NULL);
    xcb_intern_atom_reply_t *b=xcb_intern_atom_reply(c,xcb_intern_atom(c,0,sizeof proto-1,proto),NULL);
    if(!a||!b){free(a);free(b);xcb_disconnect(c);return 1;}
    xcb_atom_t del=a->atom, protocols=b->atom;free(a);free(b);
    xcb_change_property(c,XCB_PROP_MODE_REPLACE,w,protocols,XCB_ATOM_ATOM,32,1,&del);
    uint32_t fg=s->black_pixel;
    xcb_create_gc(c,gc,w,XCB_GC_FOREGROUND,&fg);
    xcb_map_window(c,w);xcb_flush(c);
    int count=0,run=1; xcb_generic_event_t *ev;
    while(run&&(ev=xcb_wait_for_event(c))){
        int type=ev->response_type&127,draw=type==XCB_EXPOSE;
        if(type==XCB_BUTTON_PRESS){
            xcb_button_press_event_t *p=(void*)ev;
            if(p->detail==1&&p->event_x>=80&&p->event_x<240&&p->event_y>=65&&p->event_y<135){count++;draw=1;}
        }else if(type==XCB_KEY_PRESS)run=0;
        else if(type==XCB_CLIENT_MESSAGE){xcb_client_message_event_t *p=(void*)ev;
            if(p->type==protocols&&p->data.data32[0]==del)run=0;}
        if(draw){
            xcb_rectangle_t r={80,65,160,70};xcb_poly_fill_rectangle(c,w,gc,1,&r);
            char label[40];snprintf(label,sizeof label,"Clicks: %d",count);
            uint32_t white=s->white_pixel;
            xcb_change_gc(c,gc,XCB_GC_FOREGROUND,&white);
            xcb_image_text_8(c,strlen(label),w,gc,100,105,label);
            xcb_change_gc(c,gc,XCB_GC_FOREGROUND,&fg);xcb_flush(c);
        }free(ev);
    }xcb_free_gc(c,gc);xcb_destroy_window(c,w);xcb_disconnect(c);return 0;
}
