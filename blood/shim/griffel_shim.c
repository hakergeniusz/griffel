#define _GNU_SOURCE 1
/* Headerless C23 shim for Griffel's GTK4 / libadwaita / GtkSourceView /
 * WebKitGTK / libspelling / GIO surface. Linked into the Blood package
 * `griffel` (symbols: gr_*). Events are emitted into the shared
 * `blood_gobj_*` pull-mode queue from the gobject package. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <netdb.h>
#include <dirent.h>
#include <errno.h>

typedef int gboolean;
typedef char gchar;
typedef void *gpointer;
typedef const void *gconstpointer;
typedef void (*GCallback)(void);
typedef void (*GAsyncReadyCallback)(gpointer, gpointer, gpointer);
typedef struct _GError GError;
extern void g_error_free(GError *error);
extern void *g_module_open(const char *file_name, int flags);
extern int g_module_symbol(void *module, const char *symbol_name, void **symbol);
extern unsigned int g_log_set_handler(const char *log_domain, unsigned int log_levels,
                                      void (*log_func)(const char *domain, unsigned int level,
                                                       const char *message, void *user_data),
                                      void *user_data);
extern unsigned int g_log_set_always_fatal(unsigned int fatal_mask);
extern unsigned int g_list_model_get_n_items(gpointer model);
extern gpointer g_list_model_get_item(gpointer model, unsigned int position);
typedef struct _GCancellable GCancellable;
typedef struct _GFile GFile;
typedef struct _GFileMonitor GFileMonitor;
typedef struct _GFileInfo GFileInfo;
typedef struct _GDateTime GDateTime;
typedef struct _GParamSpec GParamSpec;
typedef struct _GSettings GSettings;
typedef struct _GtkWidget GtkWidget;
typedef struct _GtkWindow GtkWindow;
typedef struct _GtkApplication GtkApplication;
typedef struct _GtkTextBuffer GtkTextBuffer;
typedef struct _GtkTextIter GtkTextIter;
struct _GtkTextIter {
    gpointer dummy1;
    gpointer dummy2;
    int dummy3;
    int dummy4;
    int dummy5;
    int dummy6;
    int dummy7;
    int dummy8;
    gpointer dummy9;
    gpointer dummy10;
    int dummy11;
    int dummy12;
    int dummy13;
    gpointer dummy14;
};
typedef struct _GtkTextTagTable GtkTextTagTable;
typedef struct _GtkSourceBuffer GtkSourceBuffer;
typedef struct _GtkSourceView GtkSourceView;
typedef struct _GtkSourceLanguage GtkSourceLanguage;
typedef struct _GtkSourceStyleScheme GtkSourceStyleScheme;
typedef struct _GtkSourceLanguageManager GtkSourceLanguageManager;
typedef struct _GtkSourceStyleSchemeManager GtkSourceStyleSchemeManager;
typedef struct _WebKitWebView WebKitWebView;
typedef struct _WebKitSettings WebKitSettings;
typedef struct _SpellingChecker SpellingChecker;
typedef struct _SpellingTextBufferAdapter SpellingTextBufferAdapter;
typedef struct _AdwToastOverlay AdwToastOverlay;
typedef struct _AdwToast AdwToast;
typedef struct _AdwStyleManager AdwStyleManager;
typedef struct _GtkFileDialog GtkFileDialog;
typedef struct _GtkTextTag GtkTextTag;
typedef struct _GtkTextMark GtkTextMark;
typedef struct _GtkTextView GtkTextView;
typedef struct _GtkEventController GtkEventController;
typedef struct _GtkEventControllerKey GtkEventControllerKey;
typedef struct _GtkEventControllerMotion GtkEventControllerMotion;
typedef struct _GtkEventControllerFocus GtkEventControllerFocus;
typedef struct _GMenu GMenu;
typedef struct _GMenuItem GMenuItem;
typedef struct _GMenuModel GMenuModel;
typedef struct _GVariant GVariant;
typedef struct _GSimpleAction GSimpleAction;
typedef struct _GSimpleActionGroup GSimpleActionGroup;

extern void blood_gobj_push_event(uint32_t kind, uint32_t slot, int64_t a, int64_t b,
                                  const char *text_ptr, size_t text_len);

extern gboolean adw_init(void);
extern gpointer adw_application_new(const char *application_id, int flags);
extern GtkWidget *adw_application_window_new(GtkApplication *app);
extern GtkWidget *gtk_application_window_new(GtkApplication *app);
extern GtkWidget *adw_toast_overlay_new(void);
extern void adw_toast_overlay_set_child(AdwToastOverlay *self, GtkWidget *child);
extern void adw_toast_overlay_add_toast(AdwToastOverlay *self, AdwToast *toast);
extern AdwToast *adw_toast_new(const char *title);
extern void adw_toast_set_timeout(AdwToast *self, uint32_t timeout);
extern void adw_toast_set_button_label(AdwToast *self, const char *label);
extern AdwStyleManager *adw_style_manager_get_default(void);
extern void adw_style_manager_set_color_scheme(AdwStyleManager *self, int scheme);
extern gboolean adw_style_manager_get_dark(AdwStyleManager *self);

extern void gtk_source_init(void);
extern GtkWidget *gtk_source_view_new_with_buffer(GtkSourceBuffer *buffer);
extern GtkSourceBuffer *gtk_source_buffer_new(GtkTextTagTable *table);
extern void gtk_source_buffer_set_language(GtkSourceBuffer *buffer, GtkSourceLanguage *language);
extern void gtk_source_buffer_set_style_scheme(GtkSourceBuffer *buffer, GtkSourceStyleScheme *scheme);
extern GtkSourceLanguageManager *gtk_source_language_manager_get_default(void);
extern GtkSourceLanguage *gtk_source_language_manager_get_language(GtkSourceLanguageManager *lm, const char *id);
extern GtkSourceStyleSchemeManager *gtk_source_style_scheme_manager_get_default(void);
extern GtkSourceStyleScheme *gtk_source_style_scheme_manager_get_scheme(GtkSourceStyleSchemeManager *m, const char *id);
extern void gtk_source_view_set_show_line_numbers(GtkSourceView *view, gboolean show);
extern void gtk_source_view_set_tab_width(GtkSourceView *view, unsigned int width);
extern void gtk_source_view_set_auto_indent(GtkSourceView *view, gboolean enable);
extern void gtk_source_view_set_insert_spaces_instead_of_tabs(GtkSourceView *view, gboolean enable);
extern void gtk_source_view_set_highlight_current_line(GtkSourceView *view, gboolean enable);
extern void gtk_source_view_set_show_right_margin(GtkSourceView *view, gboolean show);
extern void gtk_source_view_set_right_margin_position(GtkSourceView *view, unsigned int pos);


extern GtkWidget *webkit_web_view_new(void);
extern WebKitSettings *webkit_settings_new(void);
extern void webkit_settings_set_enable_javascript(WebKitSettings *s, gboolean enabled);
extern void webkit_settings_set_auto_load_images(WebKitSettings *s, gboolean enabled);
extern void webkit_settings_set_allow_file_access_from_file_urls(WebKitSettings *s, gboolean enabled);
extern void webkit_settings_set_enable_developer_extras(WebKitSettings *s, gboolean enabled);
typedef struct _WebKitPolicyDecision WebKitPolicyDecision;
typedef struct _WebKitNavigationAction WebKitNavigationAction;
typedef struct _WebKitURIRequest WebKitURIRequest;
extern WebKitNavigationAction *webkit_navigation_policy_decision_get_navigation_action(WebKitPolicyDecision *decision);
extern WebKitURIRequest *webkit_navigation_action_get_request(WebKitNavigationAction *action);
extern const char *webkit_uri_request_get_uri(WebKitURIRequest *request);
extern void webkit_policy_decision_ignore(WebKitPolicyDecision *decision);
extern void webkit_web_view_set_settings(WebKitWebView *view, WebKitSettings *settings);
extern WebKitSettings *webkit_web_view_get_settings(WebKitWebView *view);
extern void webkit_web_view_load_html(WebKitWebView *view, const char *content, const char *base_uri);
extern void webkit_web_view_reload(WebKitWebView *view);
extern void webkit_web_view_load_uri(WebKitWebView *view, const char *uri);
extern void webkit_web_view_set_zoom_level(WebKitWebView *view, double zoom);
extern void webkit_web_view_get_snapshot(WebKitWebView *view, int region, int options,
                                         GCancellable *cancellable,
                                         GAsyncReadyCallback callback, gpointer user_data);
extern gpointer webkit_web_view_get_snapshot_finish(WebKitWebView *view, gpointer result,
                                                    GError **error);
extern void g_main_context_wakeup(gpointer context);
extern GtkWidget *gtk_picture_new(void);
extern GtkWidget *gtk_picture_new_for_filename(const char *filename);
extern void gtk_picture_set_can_shrink(GtkWidget *picture, gboolean can_shrink);
extern void gtk_picture_set_paintable(GtkWidget *picture, gpointer paintable);
extern void gtk_picture_set_content_fit(GtkWidget *picture, int fit);
extern GtkWidget *gtk_spinner_new(void);
extern void gtk_spinner_start(GtkWidget *spinner);
extern void gtk_popover_set_pointing_to(GtkWidget *popover, const void *rect);
extern void gtk_popover_popup(GtkWidget *popover);
extern void gtk_widget_set_parent(GtkWidget *widget, GtkWidget *parent);
extern void gtk_text_view_get_iter_location(GtkTextView *view, const GtkTextIter *iter, void *rect);
extern int gtk_text_view_get_line_at_y(GtkTextView *view, GtkTextIter *target_iter, int y,
                                       int *line_top);
extern void gtk_text_view_buffer_to_window_coords(GtkTextView *view, int win_type,
                                                  int bx, int by, int *wx, int *wy);
extern void gtk_text_view_get_visible_rect(GtkTextView *view, void *rect);
extern unsigned int gtk_event_controller_get_current_event_state(GtkEventController *ctrl);
extern void gtk_gesture_set_state(void *gesture, int state);
extern gpointer gdk_texture_new_from_filename(const char *path, GError **error);
extern void gtk_label_set_wrap_mode(GtkWidget *label, int mode);
extern void gtk_label_set_selectable(GtkWidget *label, gboolean sel);
extern void gtk_widget_queue_draw(GtkWidget *widget);

extern void g_set_application_name(const char *name);
extern gboolean g_application_register(gpointer app, GCancellable *c, GError **err);
extern int g_application_get_is_remote(gpointer app);
extern void g_application_hold(gpointer app);
extern void g_application_release(gpointer app);
extern void g_application_activate(gpointer app);
extern void g_application_open(gpointer app, GFile **files, int n_files, const char *hint);
extern void g_object_unref(gpointer obj);
extern gpointer g_object_ref(gpointer obj);
extern void g_object_set(gpointer obj, const char *name, ...);
extern void g_object_set_data_full(gpointer obj, const char *key, gpointer data, void (*destroy)(gpointer));
extern gpointer g_object_get_data(gpointer obj, const char *key);
extern unsigned long g_signal_connect_data(gpointer instance, const char *signal, GCallback cb,
                                           gpointer data, void (*notify)(gpointer), int flags);
extern void g_free(void *mem);
extern char *g_file_get_path(GFile *file);
extern GFile *g_file_new_for_path(const char *path);
extern gboolean g_app_info_launch_default_for_uri(const char *uri, gpointer context, GError **error);

/* File monitoring, file metadata/xattrs, ids and time. */
extern GFileMonitor *g_file_monitor_file(GFile *file, int flags, GCancellable *c, GError **error);
extern gboolean g_file_monitor_cancel(GFileMonitor *monitor);
extern GFileInfo *g_file_query_info(GFile *file, const char *attributes, int flags,
                                    GCancellable *c, GError **error);
extern const char *g_file_info_get_attribute_string(GFileInfo *info, const char *attribute);
extern gboolean g_file_set_attribute_string(GFile *file, const char *attribute, const char *value,
                                            int flags, GCancellable *c, GError **error);
extern GDateTime *g_date_time_new_now_utc(void);
extern gchar *g_date_time_format(GDateTime *dt, const char *format);
extern void g_date_time_unref(GDateTime *dt);
extern gchar *g_uuid_string_random(void);
extern unsigned int g_source_remove(unsigned int tag);

/* Context menu / action groups / pointer hit testing. */
extern void gtk_text_view_set_extra_menu(GtkTextView *view, gpointer menu);
extern void gtk_widget_insert_action_group(GtkWidget *widget, const char *name, gpointer group);
extern GtkEventController *gtk_gesture_click_new(void);
extern void gtk_gesture_single_set_button(gpointer gesture, unsigned int button);
extern gboolean gtk_text_view_get_iter_at_location(GtkTextView *view, GtkTextIter *iter, int x, int y);
extern void gtk_text_view_window_to_buffer_coords(GtkTextView *view, int win_type,
                                                  int wx, int wy, int *bx, int *by);

/* GMenu / GAction context menu. */
extern GSimpleActionGroup *g_simple_action_group_new(void);
extern GSimpleAction *g_simple_action_new(const char *name, const void *param_type);
extern void g_action_map_add_action(gpointer action_map, GSimpleAction *action);
extern void g_variant_unref(GVariant *v);
extern GMenu *g_menu_new(void);
extern void g_menu_append(GMenu *menu, const char *label, const char *detailed_action);
extern void g_menu_append_submenu(GMenu *menu, const char *label, GMenuModel *submenu);
extern void g_menu_append_section(GMenu *menu, const char *label, GMenuModel *section);
extern void g_menu_remove_all(GMenu *menu);
extern GMenuItem *g_menu_item_new(const char *label, const char *detailed_action);
extern void g_menu_item_set_action_and_target_value(GMenuItem *item, const char *action, GVariant *target);
extern void g_menu_item_set_attribute_value(GMenuItem *item, const char *attribute, GVariant *value);
extern void g_menu_append_item(GMenu *menu, GMenuItem *item);
extern GVariant *g_variant_new_string(const char *s);
extern GVariant *g_variant_new_boolean(int b);
extern const char *g_variant_get_string(GVariant *v, size_t *length);
extern void g_strfreev(char **str_array);

/* Text tag hit testing for the misspelled-word context range. */
extern gboolean gtk_text_iter_has_tag(const GtkTextIter *iter, GtkTextTag *tag);
extern gboolean gtk_text_iter_starts_tag(const GtkTextIter *iter, GtkTextTag *tag);
extern gboolean gtk_text_iter_ends_tag(const GtkTextIter *iter, GtkTextTag *tag);
extern gboolean gtk_text_iter_backward_to_tag_toggle(GtkTextIter *iter, GtkTextTag *tag);
extern gboolean gtk_text_iter_forward_to_tag_toggle(GtkTextIter *iter, GtkTextTag *tag);
extern gboolean gtk_text_iter_starts_word(const GtkTextIter *iter);
extern gboolean gtk_text_iter_ends_word(const GtkTextIter *iter);
extern gboolean gtk_text_iter_backward_word_start(GtkTextIter *iter);
extern gboolean gtk_text_iter_forward_word_end(GtkTextIter *iter);
extern int gtk_text_iter_get_offset(const GtkTextIter *iter);

extern GSettings *g_settings_new(const char *schema_id);
extern gboolean g_settings_get_boolean(GSettings *s, const char *key);
extern gboolean g_settings_set_boolean(GSettings *s, const char *key, gboolean value);
extern int32_t g_settings_get_int(GSettings *s, const char *key);
extern gboolean g_settings_set_int(GSettings *s, const char *key, int32_t value);
extern char *g_settings_get_string(GSettings *s, const char *key);
extern gboolean g_settings_set_string(GSettings *s, const char *key, const char *value);

extern gpointer gdk_display_get_default(void);
extern gpointer gdk_display_get_clipboard(gpointer display);
extern void gdk_clipboard_set_text(gpointer clipboard, const char *text);
extern void gdk_clipboard_read_text_async(gpointer clipboard, GCancellable *c,
                                          GAsyncReadyCallback cb, gpointer data);
extern char *gdk_clipboard_read_text_finish(gpointer clipboard, gpointer result, GError **error);

extern void gtk_css_provider_load_from_data(gpointer provider, const char *data, long length);
extern void gtk_style_context_add_provider_for_display(gpointer display, gpointer provider, unsigned int priority);
extern gpointer gtk_css_provider_new(void);

extern GtkWidget *gtk_box_new(int orientation, int spacing);
extern void gtk_box_append(GtkWidget *box, GtkWidget *child);
extern void gtk_box_remove(GtkWidget *box, GtkWidget *child);
extern GtkWidget *gtk_paned_new(int orientation);
extern void gtk_paned_set_start_child(GtkWidget *paned, GtkWidget *child);
extern void gtk_paned_set_end_child(GtkWidget *paned, GtkWidget *child);
extern void gtk_paned_set_position(GtkWidget *paned, int pos);
extern int gtk_paned_get_position(GtkWidget *paned);
extern void gtk_paned_set_resize_start_child(GtkWidget *paned, gboolean resize);
extern void gtk_paned_set_resize_end_child(GtkWidget *paned, gboolean resize);
extern void gtk_paned_set_shrink_start_child(GtkWidget *paned, gboolean shrink);
extern void gtk_paned_set_shrink_end_child(GtkWidget *paned, gboolean shrink);

extern GtkWidget *gtk_header_bar_new(void);
extern void gtk_header_bar_pack_start(GtkWidget *bar, GtkWidget *child);
extern void gtk_header_bar_pack_end(GtkWidget *bar, GtkWidget *child);
extern void gtk_header_bar_set_title_widget(GtkWidget *bar, GtkWidget *child);
extern GtkWidget *gtk_label_new(const char *text);
extern void gtk_label_set_text(GtkWidget *label, const char *text);
extern void gtk_label_set_xalign(GtkWidget *label, float xalign);
extern void gtk_label_set_ellipsize(GtkWidget *label, int mode);
extern void gtk_label_set_wrap(GtkWidget *label, gboolean wrap);
extern void gtk_label_set_justify(GtkWidget *label, int justification);
extern void gtk_label_set_width_chars(GtkWidget *label, int n_chars);
extern void gtk_label_set_max_width_chars(GtkWidget *label, int n_chars);
extern GtkWidget *gtk_image_new_from_icon_name(const char *icon_name);
extern void gtk_image_set_pixel_size(GtkWidget *image, int pixel_size);
extern GtkWidget *gtk_stack_new(void);
extern void *gtk_stack_add_named(GtkWidget *stack, GtkWidget *child, const char *name);
extern void gtk_stack_set_visible_child_name(GtkWidget *stack, const char *name);
extern void gtk_widget_unparent(GtkWidget *widget);
extern GtkWidget *gtk_widget_get_parent(GtkWidget *widget);
extern gboolean gtk_widget_get_mapped(GtkWidget *widget);
extern void gtk_popover_popdown(GtkWidget *popover);
extern void gtk_menu_button_set_label(GtkWidget *menu_button, const char *label);
extern GtkWidget *gtk_window_new(void);
extern void gtk_window_set_modal(GtkWindow *window, gboolean modal);
extern void gtk_window_set_transient_for(GtkWindow *window, GtkWindow *parent);
extern void gtk_text_buffer_get_end_iter(GtkTextBuffer *buf, GtkTextIter *iter);
extern gboolean gtk_text_iter_forward_chars(GtkTextIter *iter, int count);
typedef unsigned int gr_gunichar;
extern gr_gunichar gdk_keyval_to_unicode(unsigned int keyval);
extern int g_unichar_to_utf8(gr_gunichar c, char *outbuf);
extern GtkWidget *gtk_button_new_with_label(const char *label);
extern GtkWidget *gtk_button_new_from_icon_name(const char *icon_name);
extern void gtk_button_set_label(GtkWidget *button, const char *label);
extern void gtk_button_set_child(GtkWidget *button, GtkWidget *child);
extern GtkWidget *gtk_toggle_button_new(void);
extern GtkWidget *gtk_toggle_button_new_with_label(const char *label);
extern void gtk_image_set_from_icon_name(GtkWidget *image, const char *icon_name);
extern void gtk_menu_button_set_icon_name(GtkWidget *menu_button, const char *icon_name);
extern void gtk_toggle_button_set_active(GtkWidget *button, gboolean active);
extern gboolean gtk_toggle_button_get_active(GtkWidget *button);
extern GtkWidget *gtk_popover_new(void);
extern void gtk_popover_set_child(GtkWidget *popover, GtkWidget *child);
extern void gtk_popover_set_position(GtkWidget *popover, int position);
extern GtkWidget *gtk_menu_button_new(void);
extern void gtk_menu_button_set_popover(GtkWidget *mb, GtkWidget *popover);
extern GtkWidget *gtk_revealer_new(void);
extern void gtk_revealer_set_child(GtkWidget *rev, GtkWidget *child);
extern void gtk_revealer_set_reveal_child(GtkWidget *rev, gboolean reveal);
extern gboolean gtk_revealer_get_reveal_child(GtkWidget *rev);
extern GtkWidget *gtk_entry_new(void);
extern const char *gtk_editable_get_text(GtkWidget *entry);
extern void gtk_editable_set_text(GtkWidget *entry, const char *text);
extern void gtk_entry_set_placeholder_text(GtkWidget *entry, const char *text);
extern GtkWidget *gtk_scrolled_window_new(void);
extern void gtk_scrolled_window_set_child(GtkWidget *sw, GtkWidget *child);
extern void gtk_scrolled_window_set_policy(GtkWidget *sw, int hpolicy, int vpolicy);
extern void gtk_scrolled_window_set_propagate_natural_height(GtkWidget *sw, gboolean propagate);
extern void gtk_scrolled_window_set_max_content_height(GtkWidget *sw, int height);
extern void gtk_scrolled_window_set_propagate_natural_width(GtkWidget *sw, gboolean propagate);
extern void gtk_scrolled_window_set_max_content_width(GtkWidget *sw, int width);
extern void gtk_editable_set_text(GtkWidget *editable, const char *text);
extern const char *gtk_editable_get_text(GtkWidget *editable);

extern void gtk_widget_set_visible(GtkWidget *w, gboolean visible);
extern void gtk_orientable_set_orientation(GtkWidget *orientable, int orientation);
extern gboolean gtk_widget_get_visible(GtkWidget *w);
extern void gtk_widget_set_sensitive(GtkWidget *w, gboolean sensitive);
extern gboolean gtk_widget_grab_focus(GtkWidget *w);
extern void gtk_widget_add_css_class(GtkWidget *w, const char *cls);
extern void gtk_widget_remove_css_class(GtkWidget *w, const char *cls);
extern void gtk_widget_set_halign(GtkWidget *w, int align);
extern void gtk_widget_set_valign(GtkWidget *w, int align);
extern void gtk_widget_set_hexpand(GtkWidget *w, gboolean expand);
extern void gtk_widget_set_vexpand(GtkWidget *w, gboolean expand);
extern void gtk_widget_set_margin_top(GtkWidget *w, int m);
extern void gtk_widget_set_margin_bottom(GtkWidget *w, int m);
extern void gtk_widget_set_margin_start(GtkWidget *w, int m);
extern void gtk_widget_set_margin_end(GtkWidget *w, int m);
extern void gtk_widget_set_size_request(GtkWidget *w, int width, int height);
extern void gtk_widget_set_tooltip_text(GtkWidget *w, const char *text);
extern int gtk_widget_get_width(GtkWidget *w);
extern int gtk_widget_get_height(GtkWidget *w);
extern void gtk_widget_set_child(GtkWidget *w, GtkWidget *child);
extern GtkWidget *gtk_widget_get_first_child(GtkWidget *w);
extern GtkWidget *gtk_widget_get_next_sibling(GtkWidget *w);

extern void gtk_window_set_title(GtkWindow *win, const char *title);
extern void gtk_window_set_default_size(GtkWindow *win, int w, int h);
extern void gtk_window_set_child(GtkWindow *win, GtkWidget *child);
extern void gtk_window_set_titlebar(GtkWindow *win, GtkWidget *bar);
extern void gtk_window_present(GtkWindow *win);
extern void gtk_window_close(GtkWindow *win);
extern gboolean gtk_window_is_maximized(GtkWindow *win);
extern void gtk_window_maximize(GtkWindow *win);
extern void gtk_window_unmaximize(GtkWindow *win);
extern void gtk_window_fullscreen(GtkWindow *win);
extern void gtk_window_unfullscreen(GtkWindow *win);
extern gboolean gtk_window_is_fullscreen(GtkWindow *win);
extern void gtk_window_set_default_widget(GtkWindow *win, GtkWidget *widget);
extern void gtk_accessible_update_property(gpointer self, int first_property, ...);
extern GtkWidget *gtk_search_entry_new(void);
extern void gtk_search_entry_set_placeholder_text(GtkWidget *entry, const char *text);
extern GtkWidget *gtk_switch_new(void);
extern void gtk_switch_set_active(GtkWidget *sw, gboolean active);
extern gboolean gtk_switch_get_active(GtkWidget *sw);
extern void gtk_menu_button_set_icon_name(GtkWidget *mb, const char *icon);
extern void gtk_menu_button_set_always_show_arrow(GtkWidget *mb, gboolean show);
extern void gtk_image_set_from_icon_name(GtkWidget *img, const char *icon);
extern GtkWidget *gtk_toggle_button_new(void);

extern GtkTextTagTable *gtk_text_buffer_get_tag_table(GtkTextBuffer *buf);
extern void gtk_text_buffer_create_tag(GtkTextBuffer *buf, const char *name, ...);
extern void gtk_text_buffer_remove_tag_by_name(GtkTextBuffer *buf, const char *name,
                                               const GtkTextIter *start, const GtkTextIter *end);
extern void gtk_text_buffer_apply_tag_by_name(GtkTextBuffer *buf, const char *name,
                                              const GtkTextIter *start, const GtkTextIter *end);
extern void gtk_text_buffer_get_iter_at_offset(GtkTextBuffer *buf, GtkTextIter *iter, int offset);
extern void gtk_text_buffer_get_bounds(GtkTextBuffer *buf, GtkTextIter *start, GtkTextIter *end);
extern gboolean gtk_text_buffer_get_selection_bounds(GtkTextBuffer *buf, GtkTextIter *start, GtkTextIter *end);
extern GtkTextMark *gtk_text_buffer_get_insert(GtkTextBuffer *buffer);
extern void gtk_text_buffer_get_iter_at_mark(GtkTextBuffer *buf, GtkTextIter *iter, GtkTextMark *mark);
extern GtkTextTag *gtk_text_tag_table_lookup(GtkTextTagTable *table, const char *name);
extern int gtk_text_tag_table_get_size(GtkTextTagTable *table);
extern void gtk_text_tag_set_priority(GtkTextTag *tag, int priority);
extern GtkTextBuffer *gtk_text_view_get_buffer(GtkTextView *text_view);
extern GtkEventController *gtk_event_controller_key_new(void);
extern GtkEventController *gtk_event_controller_motion_new(void);
extern GtkEventController *gtk_event_controller_focus_new(void);
extern GtkWidget *gtk_event_controller_get_widget(GtkEventController *controller);
extern GtkWidget *gtk_widget_get_root(GtkWidget *widget);
extern GtkWidget *gtk_overlay_new(void);
extern void gtk_overlay_set_child(GtkWidget *overlay, GtkWidget *child);
extern void gtk_overlay_add_overlay(GtkWidget *overlay, GtkWidget *child);
extern void gtk_overlay_set_measure_overlay(GtkWidget *overlay, GtkWidget *child, gboolean measure);
extern void gtk_menu_button_popup(GtkWidget *menu_button);
extern void gtk_widget_add_controller(GtkWidget *widget, GtkEventController *controller);
extern void gtk_event_controller_set_propagation_phase(GtkEventController *controller, int phase);
extern void g_object_set_data(gpointer obj, const char *key, gpointer data);
extern int gtk_widget_get_margin_start(GtkWidget *widget);
extern int64_t g_get_monotonic_time(void);
extern unsigned int g_timeout_add(unsigned int interval, gboolean (*func)(gpointer), gpointer data);
extern void gtk_text_buffer_select_range(GtkTextBuffer *buf, const GtkTextIter *start, const GtkTextIter *end);
extern void gtk_text_buffer_place_cursor(GtkTextBuffer *buf, const GtkTextIter *where);
extern void gtk_text_buffer_insert(GtkTextBuffer *buf, GtkTextIter *iter, const char *text, int len);
extern void gtk_text_buffer_delete(GtkTextBuffer *buf, GtkTextIter *start, GtkTextIter *end);
extern void gtk_text_buffer_get_text(GtkTextBuffer *buf, const GtkTextIter *start,
                                     const GtkTextIter *end, gboolean include_hidden);
extern char *gtk_text_buffer_get_text_alloc(GtkTextBuffer *buf); /* unused placeholder */
extern void gtk_text_buffer_set_text(GtkTextBuffer *buf, const char *text, int len);
extern void gtk_text_buffer_begin_irreversible_action(GtkTextBuffer *buf);
extern void gtk_text_buffer_end_irreversible_action(GtkTextBuffer *buf);
extern int gtk_text_buffer_get_char_count(GtkTextBuffer *buf);
extern int gtk_text_buffer_get_line_count(GtkTextBuffer *buf);
extern int gtk_text_buffer_get_start_iter_offset(GtkTextBuffer *buf); /* unused placeholder */
extern void gtk_text_buffer_begin_user_action(GtkTextBuffer *buf);
extern void gtk_text_buffer_end_user_action(GtkTextBuffer *buf);
extern gboolean gtk_text_buffer_undo(GtkTextBuffer *buf);
extern gboolean gtk_text_buffer_redo(GtkTextBuffer *buf);
extern void gtk_text_view_scroll_to_iter(GtkWidget *view, const GtkTextIter *iter,
                                         double within_margin, gboolean use_align,
                                         double xalign, double yalign);
extern void gtk_text_view_set_left_margin(GtkWidget *view, int margin);
extern void gtk_text_view_set_right_margin(GtkWidget *view, int margin);
extern void gtk_text_view_set_top_margin(GtkWidget *view, int margin);
extern void gtk_text_view_set_bottom_margin(GtkWidget *view, int margin);
extern void gtk_text_view_set_wrap_mode(GtkWidget *view, int mode);
extern void gtk_text_view_set_pixels_above_lines(GtkWidget *view, int pixels);
extern void gtk_text_view_set_pixels_below_lines(GtkWidget *view, int pixels);
extern void gtk_text_view_set_indent(GtkWidget *view, int indent);

extern int gtk_text_iter_get_offset(const GtkTextIter *iter);
extern int gtk_text_iter_get_line(const GtkTextIter *iter);
extern int gtk_text_iter_get_line_offset(const GtkTextIter *iter);
extern void gtk_text_iter_set_offset(GtkTextIter *iter, int offset);
extern void gtk_text_iter_set_line(GtkTextIter *iter, int line);
extern gboolean gtk_text_iter_ends_line(const GtkTextIter *iter);
extern gboolean gtk_text_iter_forward_to_line_end(GtkTextIter *iter);
extern char *gtk_text_iter_get_text(const GtkTextIter *start, const GtkTextIter *end);

extern GtkFileDialog *gtk_file_dialog_new(void);
extern void gtk_file_dialog_set_title(GtkFileDialog *self, const char *title);
extern void gtk_file_dialog_set_initial_name(GtkFileDialog *self, const char *name);
extern void gtk_file_dialog_set_initial_file(GtkFileDialog *self, GFile *file);
extern void gtk_file_dialog_set_initial_folder(GtkFileDialog *self, GFile *file);
extern void gtk_file_dialog_open(GtkFileDialog *self, GtkWindow *parent, GCancellable *c,
                                 GAsyncReadyCallback cb, gpointer data);
extern GFile *gtk_file_dialog_open_finish(GtkFileDialog *self, gpointer result, GError **error);
extern void gtk_file_dialog_save(GtkFileDialog *self, GtkWindow *parent, GCancellable *c,
                                 GAsyncReadyCallback cb, gpointer data);
extern GFile *gtk_file_dialog_save_finish(GtkFileDialog *self, gpointer result, GError **error);

/* Shared gobject queue event kinds / Griffel slots. */
enum {
    GR_EV_CLICKED = 1u,
    GR_EV_TOGGLED = 2u,
    GR_EV_TEXT_CHANGED = 3u,
    GR_EV_VALUE_CHANGED = 4u,
    GR_EV_CLOSE_REQUEST = 7u,
    GR_EV_TIMEOUT = 8u,
    GR_EV_SIGNAL = 17u,
    GR_EV_PRESS = 25u,
    GR_EV_FILE_CHOSEN = 13u,
    GR_EV_APP_ACTIVATE = 23u,
    GR_EV_RESIZE = 24u,
};
enum {
    GR_SLOT_APP_ACTIVATE = 1u,
    GR_SLOT_WIN_CLOSE = 2u,
    GR_SLOT_BUFFER = 10u,
    GR_SLOT_KEY = 12u,
    GR_SLOT_CURSOR = 11u,
    GR_SLOT_ENTRY_CHANGED = 13u,
    GR_SLOT_ENTRY_ACTIVATE = 14u,
    GR_SLOT_ACTION = 30u,
    GR_SLOT_FILE_OPEN = 40u,
    GR_SLOT_FILE_SAVE = 41u,
    GR_SLOT_FILE_SAVE_AS = 42u,
    GR_SLOT_EXPORT_HTML = 43u,
    GR_SLOT_EXPORT_ODT = 44u,
    GR_SLOT_EXPORT_PDF = 45u,
    GR_SLOT_EXPORT_ADVANCED = 46u,
    GR_SLOT_EXPORT_DIALOG_CLOSE = 47u,
    GR_SLOT_PREVIEW_WIN_CLOSE = 48u,
    GR_SLOT_FILE_IMAGE = 49u,
    GR_SLOT_UNSAVED_DIALOG_CLOSE = 50u,
    GR_SLOT_INFO_DIALOG_CLOSE = 51u,
    GR_SLOT_SEARCH_ENTRY = 20u,
    GR_SLOT_REPLACE_ENTRY = 21u,
    GR_SLOT_SEARCH_ACTIVATE = 22u,
    GR_SLOT_SPELL_LANG = 52u,
    GR_SLOT_RECOVERY_DIALOG_CLOSE = 53u,
    GR_SLOT_APP_OPEN = 54u,
    GR_SLOT_HOVER_TOP = 65u,
    GR_SLOT_EDITOR_LEAVE = 66u,
    GR_SLOT_PREVIEW_LOADED = 67u,
    GR_SLOT_PEEK_RESULT = 68u,
    GR_SLOT_PEEK_LINK = 69u,
    GR_SLOT_PEEK_CLOSED = 70u,
};

/* GFileMonitorEvent values (gio/gioenums.h), repeated for the headerless shim. */
enum {
    GR_FM_CHANGED = 0,
    GR_FM_CHANGES_DONE = 1,
    GR_FM_DELETED = 2,
    GR_FM_CREATED = 3,
    GR_FM_ATTRIBUTE_CHANGED = 4,
    GR_FM_MOVED = 7,
    GR_FM_RENAMED = 8,
};
#define GR_FILE_MONITOR_WATCH_MOVES (1 << 3)

static gboolean gr_view_key_cb(GtkEventControllerKey *ctrl, unsigned int keyval,
                               unsigned int keycode, unsigned int state, gpointer data);
static gboolean gr_window_key_cb(GtkEventControllerKey *ctrl, unsigned int keyval,
                                 unsigned int keycode, unsigned int state, gpointer data);
static void gr_install_key_controller(GtkWidget *view);
static void gr_spell_install_view(GtkWidget *view, GtkTextBuffer *buffer);

static char *gr_str(const uint8_t *ptr, size_t len) {
    char *s = (char *)malloc(len + 1u);
    if (!s) return NULL;
    if (len && ptr) memcpy(s, ptr, len);
    s[len] = '\0';
    return s;
}

static size_t gr_copy_out(const char *s, uint8_t *out, size_t cap) {
    if (!s || !out || cap == 0u) return 0u;
    size_t n = strlen(s);
    if (n > cap - 1u) n = cap - 1u;
    memcpy(out, s, n);
    out[n] = 0u;
    return n;
}

/* Events carry the owning window context in RawEvent.b (Blood routes per
   window); keyval is no longer needed there because Blood handles keys by
   action code and UTF-8 text. */
static void gr_emit_ctx(uint64_t ctx, uint32_t kind, uint32_t slot, int64_t a, int64_t b,
                        const char *text) {
    blood_gobj_push_event(kind, slot, a, (int64_t)ctx, text, text ? strlen(text) : 0u);
}

static void gr_emit(uint32_t kind, uint32_t slot, int64_t a, int64_t b, const char *text) {
    blood_gobj_push_event(kind, slot, a, b, text, text ? strlen(text) : 0u);
}

/* Wake the pull-event loop from a worker thread or a debounce timer without
   touching GTK. EV_WAKE (9) is ignored by Blood's event dispatcher. */
void gr_scan_wake(void) {
    blood_gobj_push_event(9u, 0u, 0, 0, NULL, 0);
    g_main_context_wakeup(NULL);
}

static gboolean gr_wake_timeout_cb(gpointer data) {
    (void)data;
    gr_scan_wake();
    return 0; /* G_SOURCE_REMOVE */
}

void gr_wake_after_ms(uint32_t ms) {
    if (ms == 0u) {
        gr_scan_wake();
        return;
    }
    g_timeout_add(ms, gr_wake_timeout_cb, NULL);
}

/* Every widget belongs to the toplevel window / auxiliary dialog that carries
   its window context id; callbacks derive the context from the widget tree. */
static uint64_t gr_ctx_of_widget(GtkWidget *widget) {
    if (!widget) return 0u;
    GtkWidget *p = widget;
    while (p) {
        uint64_t ctx = (uint64_t)(uintptr_t)g_object_get_data((gpointer)p, "gr-ctx");
        if (ctx) return ctx;
        p = gtk_widget_get_parent(p);
    }
    return 0u;
}

static uint64_t gr_ctx_of_object(gpointer obj) {
    return obj ? (uint64_t)(uintptr_t)g_object_get_data(obj, "gr-ctx") : 0u;
}

static void gr_action_cb(GtkWidget *widget, gpointer data) {
    (void)data;
    const char *action = (const char *)g_object_get_data((gpointer)widget, "gr-action");
    gr_emit_ctx(gr_ctx_of_widget(widget), GR_EV_CLICKED, GR_SLOT_ACTION, 0, 0, action);
}

static void gr_slot_click_cb(GtkWidget *widget, gpointer data) {
    gr_emit_ctx(gr_ctx_of_widget(widget), GR_EV_CLICKED, (uint32_t)(uintptr_t)data, 0, 0, NULL);
}

static void gr_toggle_cb(GtkWidget *widget, gpointer data) {
    (void)data;
    const char *action = (const char *)g_object_get_data((gpointer)widget, "gr-action");
    int32_t active = gtk_toggle_button_get_active(widget) ? 1 : 0;
    gr_emit_ctx(gr_ctx_of_widget(widget), GR_EV_TOGGLED, GR_SLOT_ACTION, active, 0, action);
}

static void gr_app_activate_cb(GtkApplication *app, gpointer data) {
    (void)app; (void)data;
    gr_emit(GR_EV_APP_ACTIVATE, GR_SLOT_APP_ACTIVATE, 0, 0, NULL);
}

/* Files forwarded from a secondary instance (or desktop open) arrive on the
   primary instance's GApplication "open" signal. Pack them newline-separated
   into one context-less event; Blood routes each path per window. */
static void gr_app_open_cb(gpointer app, gpointer files_ptr, int n_files,
                           const char *hint, gpointer data) {
    (void)app; (void)hint; (void)data;
    GFile **files = (GFile **)files_ptr;
    if (!files || n_files <= 0) return;
    char joined[32768];
    size_t used = 0;
    joined[0] = 0;
    for (int i = 0; i < n_files; i++) {
        if (!files[i]) continue;
        char *path = g_file_get_path(files[i]);
        if (!path) continue;
        size_t len = strlen(path);
        if (used + len + 2 < sizeof(joined)) {
            if (used > 0) { joined[used++] = '\n'; joined[used] = 0; }
            memcpy(joined + used, path, len);
            used += len;
            joined[used] = 0;
        }
        g_free(path);
    }
    if (joined[0]) gr_emit_ctx(0u, GR_EV_FILE_CHOSEN, GR_SLOT_APP_OPEN, 1, 0, joined);
}

static gboolean gr_win_close_cb(GtkWidget *win, gpointer data) {
    uint32_t slot = data ? (uint32_t)(uintptr_t)data : GR_SLOT_WIN_CLOSE;
    uint64_t ctx = gr_ctx_of_object((gpointer)win);
    if (slot == GR_SLOT_WIN_CLOSE) {
        if (g_object_get_data((gpointer)win, "gr-allow-close")) return 0;
        /* Let Blood run the unsaved-changes guard before closing. */
        gr_emit_ctx(ctx, GR_EV_CLOSE_REQUEST, slot, 0, 0, NULL);
        return 1;
    }
    gr_emit_ctx(ctx, GR_EV_CLOSE_REQUEST, slot, 0, 0, NULL);
    return 0;
}

/* Escape on a custom auxiliary dialog asks the window to close; the regular
   close-request callback then emits the slot event so Blood can clear state. */
static gboolean gr_aux_key_cb(GtkEventControllerKey *ctrl, unsigned int keyval,
                              unsigned int keycode, unsigned int state, gpointer data) {
    (void)ctrl; (void)keycode; (void)state;
    if (keyval == 0xff1bu && data) {
        gtk_window_close((GtkWindow *)data);
        return 1;
    }
    return 0;
}

static void gr_buffer_changed_cb(GtkTextBuffer *buf, gpointer data) {
    (void)data;
    gr_emit_ctx(gr_ctx_of_object((gpointer)buf), GR_EV_TEXT_CHANGED, GR_SLOT_BUFFER, 0, 0, NULL);
}

static void gr_buffer_cursor_cb(GtkTextBuffer *buf, gpointer data) {
    (void)data;
    gr_emit_ctx(gr_ctx_of_object((gpointer)buf), GR_EV_VALUE_CHANGED, GR_SLOT_CURSOR, 0, 0, NULL);
}

static void gr_entry_changed_cb(GtkWidget *entry, gpointer data) {
    uint32_t slot = (uint32_t)(uintptr_t)data;
    gr_emit_ctx(gr_ctx_of_widget(entry), GR_EV_VALUE_CHANGED, slot, 0, 0,
                gtk_editable_get_text(entry));
}

static void gr_entry_activate_cb(GtkWidget *entry, gpointer data) {
    uint32_t slot = (uint32_t)(uintptr_t)data;
    gr_emit_ctx(gr_ctx_of_widget(entry), GR_EV_CLICKED, slot, 0, 0,
                gtk_editable_get_text(entry));
}

static void gr_file_cb(gpointer source, gpointer result, gpointer data) {
    uint32_t slot = (uint32_t)(uintptr_t)data;
    uint64_t ctx = gr_ctx_of_object(source);
    GFile *file = NULL;
    GError *err = NULL;
    if (slot == GR_SLOT_FILE_OPEN || slot == GR_SLOT_FILE_IMAGE) {
        file = gtk_file_dialog_open_finish((GtkFileDialog *)source, result, &err);
    } else {
        file = gtk_file_dialog_save_finish((GtkFileDialog *)source, result, &err);
    }
    if (err) g_error_free(err);
    char *path = file ? g_file_get_path(file) : NULL;
    gr_emit_ctx(ctx, GR_EV_FILE_CHOSEN, slot, file ? 1 : 0, 0, path);
    if (path) g_free(path);
    if (file) g_object_unref(file);
    g_object_unref(source);
}

static void gr_clipboard_read_cb(gpointer clipboard, gpointer result, gpointer data) {
    (void)data;
    GError *err = NULL;
    char *text = gdk_clipboard_read_text_finish(clipboard, result, &err);
    if (err) g_error_free(err);
    gr_emit(GR_EV_VALUE_CHANGED, 50u, 0, 0, text);
    if (text) g_free(text);
}

/* ---------------- Application / window / theme ---------------- */

static gboolean gr_tick_cb(gpointer data) {
    (void)data;
    /* Coalesced frame tick keeps the Blood event loop ticking for timers
       (autosave, geometry, debounced preview/stats) while idle/focusless. */
    blood_gobj_push_event(10u, 0u, 0, 0, NULL, 0u);
    return 1;
}

uint64_t gr_app_new(const uint8_t *id_ptr, size_t id_len) {
    (void)adw_init();
    gtk_source_init();
    static gboolean tick_started = 0;
    if (!tick_started) {
        tick_started = 1;
        g_timeout_add(50u, gr_tick_cb, NULL);
    }
    /* GtkRecentManager records the registering application by this name;
       without it add_item() warns and does not persist the entry. */
    g_set_application_name("Griffel");
    char *id = gr_str(id_ptr, id_len);
    /* G_APPLICATION_HANDLES_OPEN (4): remote instances forward files to the
       primary instance's "open" signal instead of dropping them. */
    gpointer app = adw_application_new(id ? id : "io.github.hakergeniusz.Griffel-blood", 4);
    free(id);
    if (!app) return 0u;
    g_signal_connect_data(app, "activate", (GCallback)gr_app_activate_cb, NULL, NULL, 0);
    g_signal_connect_data(app, "open", (GCallback)gr_app_open_cb, NULL, NULL, 0);
    GError *err = NULL;
    if (!g_application_register(app, NULL, &err)) {
        if (err) g_error_free(err);
        g_object_unref(app);
        return 0u;
    }
    if (!g_application_get_is_remote(app)) g_application_hold(app);
    return (uint64_t)(uintptr_t)app;
}

int32_t gr_app_is_remote(uint64_t app) {
    return (app && g_application_get_is_remote((gpointer)(uintptr_t)app)) ? 1 : 0;
}

void gr_app_activate(uint64_t app) {
    if (app) g_application_activate((gpointer)(uintptr_t)app);
}

void gr_app_release(uint64_t app) {
    if (app) g_application_release((gpointer)(uintptr_t)app);
}

void gr_app_open(uint64_t app, const uint8_t *paths, size_t n) {
    if (!app || !paths || n == 0u) return;
    char *joined = gr_str(paths, n);
    if (!joined) return;
    GFile *files[64];
    int count = 0;
    char *save = joined;
    while (save && *save && count < 64) {
        char *nl = strchr(save, '\n');
        if (nl) *nl = 0;
        if (*save) {
            GFile *f = g_file_new_for_path(save);
            if (f) files[count++] = f;
        }
        if (!nl) break;
        save = nl + 1;
    }
    if (count > 0) g_application_open((gpointer)(uintptr_t)app, files, count, NULL);
    for (int i = 0; i < count; i++) g_object_unref(files[i]);
    free(joined);
}

static gboolean gr_hover_motion_cb(GtkEventControllerMotion *ctrl, double x, double y,
                                   gpointer data) {
    (void)x; (void)data;
    if (y <= 56.0) {
        static int64_t last_ms = 0;
        int64_t now = g_get_monotonic_time() / 1000;
        if (now - last_ms >= 80) {
            last_ms = now;
            GtkWidget *w = gtk_event_controller_get_widget((GtkEventController *)ctrl);
            gr_emit_ctx(gr_ctx_of_widget(w), GR_EV_VALUE_CHANGED, GR_SLOT_HOVER_TOP, 0, 0, NULL);
        }
    }
    return 0;
}

uint64_t gr_window_new(uint64_t app) {
    if (!app) return 0u;
    GtkWidget *win = gtk_application_window_new((GtkApplication *)(uintptr_t)app);
    if (!win) return 0u;
    g_signal_connect_data(win, "close-request", (GCallback)gr_win_close_cb, NULL, NULL, 0);
    GtkEventController *kctrl = gtk_event_controller_key_new();
    if (kctrl) {
        g_signal_connect_data(kctrl, "key-pressed", (GCallback)gr_window_key_cb, NULL, NULL, 0);
        gtk_event_controller_set_propagation_phase(kctrl, 1 /* GTK_PHASE_CAPTURE */);
        gtk_widget_add_controller(win, kctrl);
    }
    GtkEventController *mctrl = gtk_event_controller_motion_new();
    if (mctrl) {
        g_signal_connect_data(mctrl, "motion", (GCallback)gr_hover_motion_cb, NULL, NULL, 0);
        gtk_widget_add_controller(win, mctrl);
    }
    return (uint64_t)(uintptr_t)win;
}

void gr_window_set_ctx(uint64_t win, uint64_t ctx) {
    if (win) g_object_set_data((gpointer)(uintptr_t)win, "gr-ctx", (gpointer)(uintptr_t)ctx);
}

void gr_window_set_child(uint64_t win, uint64_t child) {
    if (win) gtk_window_set_child((GtkWindow *)(uintptr_t)win, (GtkWidget *)(uintptr_t)child);
}
void gr_window_set_title(uint64_t win, const uint8_t *p, size_t n) {
    if (!win) return;
    char *s = gr_str(p, n);
    gtk_window_set_title((GtkWindow *)(uintptr_t)win, s ? s : "");
    free(s);
}
void gr_window_set_default_size(uint64_t win, int32_t w, int32_t h) {
    if (win) gtk_window_set_default_size((GtkWindow *)(uintptr_t)win, w, h);
}
void gr_window_set_titlebar(uint64_t win, uint64_t bar) {
    if (win) gtk_window_set_titlebar((GtkWindow *)(uintptr_t)win, (GtkWidget *)(uintptr_t)bar);
}
void gr_window_present(uint64_t win) {
    if (win) gtk_window_present((GtkWindow *)(uintptr_t)win);
}
void gr_window_close(uint64_t win) {
    if (!win) return;
    g_object_set_data((gpointer)(uintptr_t)win, "gr-allow-close", (gpointer)1);
    gtk_window_close((GtkWindow *)(uintptr_t)win);
}
int32_t gr_window_get_width(uint64_t win) {
    return win ? gtk_widget_get_width((GtkWidget *)(uintptr_t)win) : 0;
}
int32_t gr_window_get_height(uint64_t win) {
    return win ? gtk_widget_get_height((GtkWidget *)(uintptr_t)win) : 0;
}
int32_t gr_window_is_maximized(uint64_t win) {
    return win && gtk_window_is_maximized((GtkWindow *)(uintptr_t)win) ? 1 : 0;
}
int32_t gr_window_is_fullscreen(uint64_t win) {
    return win && gtk_window_is_fullscreen((GtkWindow *)(uintptr_t)win) ? 1 : 0;
}
void gr_window_maximize(uint64_t win) {
    if (win) gtk_window_maximize((GtkWindow *)(uintptr_t)win);
}
void gr_window_unmaximize(uint64_t win) {
    if (win) gtk_window_unmaximize((GtkWindow *)(uintptr_t)win);
}
void gr_window_fullscreen(uint64_t win) {
    if (win) gtk_window_fullscreen((GtkWindow *)(uintptr_t)win);
}
void gr_window_unfullscreen(uint64_t win) {
    if (win) gtk_window_unfullscreen((GtkWindow *)(uintptr_t)win);
}
uint64_t gr_aux_window_new(uint64_t parent, const uint8_t *p, size_t n, int32_t w, int32_t h,
                           uint32_t close_slot, int32_t modal) {
    GtkWidget *win = gtk_window_new();
    if (!win) return 0u;
    if (parent) {
        uint64_t pctx = gr_ctx_of_widget((GtkWidget *)(uintptr_t)parent);
        if (pctx) g_object_set_data((gpointer)win, "gr-ctx", (gpointer)(uintptr_t)pctx);
    }
    char *title = gr_str(p, n);
    gtk_window_set_title((GtkWindow *)(uintptr_t)win, title ? title : "");
    free(title);
    gtk_window_set_default_size((GtkWindow *)(uintptr_t)win, w, h);
    if (parent) gtk_window_set_transient_for((GtkWindow *)(uintptr_t)win, (GtkWindow *)(uintptr_t)parent);
    if (modal) gtk_window_set_modal((GtkWindow *)(uintptr_t)win, 1);
    g_signal_connect_data(win, "close-request", (GCallback)gr_win_close_cb,
                          (gpointer)(uintptr_t)close_slot, NULL, 0);
    GtkEventController *kctrl = gtk_event_controller_key_new();
    if (kctrl) {
        g_signal_connect_data(kctrl, "key-pressed", (GCallback)gr_aux_key_cb, win, NULL, 0);
        gtk_event_controller_set_propagation_phase(kctrl, 1);
        gtk_widget_add_controller(win, kctrl);
    }
    return (uint64_t)(uintptr_t)win;
}

void gr_css_load(const uint8_t *p, size_t n) {
    char *css = gr_str(p, n);
    gpointer display = gdk_display_get_default();
    if (display && css) {
        gpointer prov = gtk_css_provider_new();
        gtk_css_provider_load_from_data(prov, css, -1);
        gtk_style_context_add_provider_for_display(display, prov, 600u);
        g_object_unref(prov);
    }
    free(css);
}

void gr_color_scheme_set(int32_t scheme) {
    AdwStyleManager *sm = adw_style_manager_get_default();
    if (sm) adw_style_manager_set_color_scheme(sm, scheme);
}
int32_t gr_color_scheme_dark(void) {
    AdwStyleManager *sm = adw_style_manager_get_default();
    return (sm && adw_style_manager_get_dark(sm)) ? 1 : 0;
}

/* ---------------- Containers & generic widgets ---------------- */

uint64_t gr_box_new(int32_t vertical, int32_t spacing) {
    return (uint64_t)(uintptr_t)gtk_box_new(vertical ? 1 : 0, spacing);
}
void gr_box_append(uint64_t box, uint64_t child) {
    if (box) gtk_box_append((GtkWidget *)(uintptr_t)box, (GtkWidget *)(uintptr_t)child);
}
void gr_box_remove(uint64_t box, uint64_t child) {
    if (box) gtk_box_remove((GtkWidget *)(uintptr_t)box, (GtkWidget *)(uintptr_t)child);
}
void gr_box_clear(uint64_t box) {
    if (!box) return;
    GtkWidget *b = (GtkWidget *)(uintptr_t)box;
    for (;;) {
        GtkWidget *child = gtk_widget_get_first_child(b);
        if (!child) break;
        gtk_box_remove(b, child);
    }
}
uint64_t gr_paned_new(int32_t vertical) {
    return (uint64_t)(uintptr_t)gtk_paned_new(vertical ? 1 : 0);
}
void gr_paned_set_start_child(uint64_t paned, uint64_t child) {
    if (paned) gtk_paned_set_start_child((GtkWidget *)(uintptr_t)paned, (GtkWidget *)(uintptr_t)child);
}
void gr_paned_set_end_child(uint64_t paned, uint64_t child) {
    if (paned) gtk_paned_set_end_child((GtkWidget *)(uintptr_t)paned, (GtkWidget *)(uintptr_t)child);
}
void gr_paned_set_position(uint64_t paned, int32_t pos) {
    if (paned) gtk_paned_set_position((GtkWidget *)(uintptr_t)paned, pos);
}
int32_t gr_paned_get_position(uint64_t paned) {
    return paned ? gtk_paned_get_position((GtkWidget *)(uintptr_t)paned) : 0;
}
void gr_paned_set_resize(uint64_t paned, int32_t start, int32_t end) {
    if (!paned) return;
    gtk_paned_set_resize_start_child((GtkWidget *)(uintptr_t)paned, start != 0);
    gtk_paned_set_resize_end_child((GtkWidget *)(uintptr_t)paned, end != 0);
    /* Allow panes to shrink past their minimum so the collapsed editor-only
       position (1000000) can actually reclaim the preview width. */
    gtk_paned_set_shrink_start_child((GtkWidget *)(uintptr_t)paned, 1);
    gtk_paned_set_shrink_end_child((GtkWidget *)(uintptr_t)paned, 1);
}

uint64_t gr_header_bar_new(void) {
    return (uint64_t)(uintptr_t)gtk_header_bar_new();
}
void gr_header_bar_pack_start(uint64_t bar, uint64_t child) {
    if (bar) gtk_header_bar_pack_start((GtkWidget *)(uintptr_t)bar, (GtkWidget *)(uintptr_t)child);
}
void gr_header_bar_pack_end(uint64_t bar, uint64_t child) {
    if (bar) gtk_header_bar_pack_end((GtkWidget *)(uintptr_t)bar, (GtkWidget *)(uintptr_t)child);
}
void gr_header_bar_set_title_widget(uint64_t bar, uint64_t child) {
    if (bar) gtk_header_bar_set_title_widget((GtkWidget *)(uintptr_t)bar, (GtkWidget *)(uintptr_t)child);
}
uint64_t gr_label_new(const uint8_t *p, size_t n) {
    char *s = gr_str(p, n);
    GtkWidget *w = gtk_label_new(s ? s : "");
    free(s);
    return (uint64_t)(uintptr_t)w;
}
void gr_label_set_text(uint64_t lbl, const uint8_t *p, size_t n) {
    if (!lbl) return;
    char *s = gr_str(p, n);
    gtk_label_set_text((GtkWidget *)(uintptr_t)lbl, s ? s : "");
    free(s);
}
void gr_label_set_xalign(uint64_t lbl, float align) {
    if (lbl) gtk_label_set_xalign((GtkWidget *)(uintptr_t)lbl, align);
}
void gr_label_set_ellipsize(uint64_t lbl, int32_t mode) {
    if (lbl) gtk_label_set_ellipsize((GtkWidget *)(uintptr_t)lbl, mode);
}
void gr_label_set_wrap(uint64_t lbl, int32_t wrap) {
    if (lbl) gtk_label_set_wrap((GtkWidget *)(uintptr_t)lbl, wrap != 0);
}
void gr_label_set_justify(uint64_t lbl, int32_t justify) {
    if (lbl) gtk_label_set_justify((GtkWidget *)(uintptr_t)lbl, justify);
}
void gr_label_set_width_chars(uint64_t lbl, int32_t chars) {
    if (lbl) gtk_label_set_width_chars((GtkWidget *)(uintptr_t)lbl, chars);
}
void gr_label_set_max_width_chars(uint64_t lbl, int32_t chars) {
    if (lbl) gtk_label_set_max_width_chars((GtkWidget *)(uintptr_t)lbl, chars);
}
uint64_t gr_image_new(const uint8_t *p, size_t n, int32_t pixel_size) {
    char *s = gr_str(p, n);
    GtkWidget *w = gtk_image_new_from_icon_name(s ? s : "");
    if (w && pixel_size > 0) gtk_image_set_pixel_size(w, pixel_size);
    free(s);
    return (uint64_t)(uintptr_t)w;
}

uint64_t gr_button_new(const uint8_t *p, size_t n) {
    char *s = gr_str(p, n);
    GtkWidget *w = gtk_button_new_with_label(s ? s : "");
    free(s);
    return (uint64_t)(uintptr_t)w;
}
uint64_t gr_icon_button_new(const uint8_t *p, size_t n) {
    char *s = gr_str(p, n);
    GtkWidget *w = gtk_button_new_from_icon_name(s ? s : "document-new");
    free(s);
    return (uint64_t)(uintptr_t)w;
}
void gr_button_set_label(uint64_t btn, const uint8_t *p, size_t n) {
    if (!btn) return;
    char *s = gr_str(p, n);
    gtk_button_set_label((GtkWidget *)(uintptr_t)btn, s ? s : "");
    free(s);
}
void gr_button_set_tooltip(uint64_t w, const uint8_t *p, size_t n) {
    if (!w) return;
    char *s = gr_str(p, n);
    gtk_widget_set_tooltip_text((GtkWidget *)(uintptr_t)w, s ? s : NULL);
    free(s);
}
/* Explicit accessible name (GTK4 GTK_ACCESSIBLE_PROPERTY_LABEL == 4). */
void gr_widget_set_accessible_label(uint64_t w, const uint8_t *p, size_t n) {
    if (!w) return;
    char *s = gr_str(p, n);
    if (s) gtk_accessible_update_property((gpointer)(uintptr_t)w, 4, s, -1);
    free(s);
}
void gr_widget_set_accessible_description(uint64_t w, const uint8_t *p, size_t n) {
    if (!w) return;
    char *s = gr_str(p, n);
    if (s) gtk_accessible_update_property((gpointer)(uintptr_t)w, 1, s, -1);
    free(s);
}
uint64_t gr_action_icon_button_new(const uint8_t *icon, size_t in,
                                   const uint8_t *action, size_t an) {
    char *i = gr_str(icon, in);
    char *a = gr_str(action, an);
    GtkWidget *w = gtk_button_new_from_icon_name(i ? i : "document-new");
    if (a) {
        g_object_set_data_full((gpointer)w, "gr-action", a, g_free);
        a = NULL;
        g_signal_connect_data(w, "clicked", (GCallback)gr_action_cb, NULL, NULL, 0);
    }
    free(i);
    free(a);
    return (uint64_t)(uintptr_t)w;
}
uint64_t gr_toggle_icon_action_new(const uint8_t *icon, size_t in,
                                   const uint8_t *action, size_t an) {
    char *i = gr_str(icon, in);
    char *a = gr_str(action, an);
    GtkWidget *w = gtk_toggle_button_new();
    GtkWidget *img = gtk_image_new_from_icon_name(i ? i : "pan-end-symbolic");
    gtk_button_set_child(w, img);
    if (a) {
        g_object_set_data_full((gpointer)w, "gr-action", a, g_free);
        a = NULL;
        g_signal_connect_data(w, "toggled", (GCallback)gr_toggle_cb, NULL, NULL, 0);
    }
    free(i);
    free(a);
    return (uint64_t)(uintptr_t)w;
}
void gr_menu_button_set_icon(uint64_t mb, const uint8_t *p, size_t n) {
    if (!mb) return;
    char *s = gr_str(p, n);
    gtk_menu_button_set_icon_name((GtkWidget *)(uintptr_t)mb, s ? s : "open-menu-symbolic");
    free(s);
}
void gr_button_set_icon(uint64_t w, const uint8_t *p, size_t n) {
    if (!w) return;
    char *s = gr_str(p, n);
    GtkWidget *child = gtk_widget_get_first_child((GtkWidget *)(uintptr_t)w);
    if (child && s) gtk_image_set_from_icon_name(child, s);
    free(s);
}
void gr_menu_button_set_always_show_arrow(uint64_t mb, int32_t show) {
    if (mb) gtk_menu_button_set_always_show_arrow((GtkWidget *)(uintptr_t)mb, show != 0);
}
uint64_t gr_search_entry_new(void) {
    return (uint64_t)(uintptr_t)gtk_search_entry_new();
}
static gboolean gr_switch_state_set_cb(GtkWidget *sw, gboolean state, gpointer data) {
    (void)data;
    const char *action = (const char *)g_object_get_data((gpointer)sw, "gr-action");
    gr_emit_ctx(gr_ctx_of_widget(sw), GR_EV_TOGGLED, GR_SLOT_ACTION, state ? 1 : 0, 0, action);
    return 0; /* let the default handler apply the state */
}
uint64_t gr_switch_action_new(int32_t active, const uint8_t *action, size_t an) {
    GtkWidget *w = gtk_switch_new();
    if (!w) return 0u;
    gtk_switch_set_active(w, active != 0);
    char *a = gr_str(action, an);
    if (a) {
        g_object_set_data_full((gpointer)w, "gr-action", a, g_free);
        a = NULL;
        g_signal_connect_data(w, "state-set", (GCallback)gr_switch_state_set_cb, NULL, NULL, 0);
    }
    free(a);
    return (uint64_t)(uintptr_t)w;
}
void gr_switch_set_active(uint64_t sw, int32_t active) {
    if (sw) gtk_switch_set_active((GtkWidget *)(uintptr_t)sw, active != 0);
}
void gr_window_set_default_widget(uint64_t win, uint64_t w) {
    if (win) gtk_window_set_default_widget((GtkWindow *)(uintptr_t)win, (GtkWidget *)(uintptr_t)w);
}
uint64_t gr_action_button_new(const uint8_t *label, size_t ln, const uint8_t *action, size_t an) {
    char *l = gr_str(label, ln);
    char *a = gr_str(action, an);
    GtkWidget *w = gtk_button_new_with_label(l ? l : "");
    if (a) {
        g_object_set_data_full((gpointer)w, "gr-action", a, g_free);
        a = NULL;
        g_signal_connect_data(w, "clicked", (GCallback)gr_action_cb, NULL, NULL, 0);
    }
    free(l);
    free(a);
    return (uint64_t)(uintptr_t)w;
}
uint64_t gr_toggle_action_new(const uint8_t *label, size_t ln, const uint8_t *action, size_t an) {
    char *l = gr_str(label, ln);
    char *a = gr_str(action, an);
    GtkWidget *w = gtk_toggle_button_new_with_label(l ? l : "");
    if (a) {
        g_object_set_data_full((gpointer)w, "gr-action", a, g_free);
        a = NULL;
        g_signal_connect_data(w, "toggled", (GCallback)gr_toggle_cb, NULL, NULL, 0);
    }
    free(l);
    free(a);
    return (uint64_t)(uintptr_t)w;
}
void gr_widget_set_action_active(uint64_t w, int32_t active) {
    if (w) gtk_toggle_button_set_active((GtkWidget *)(uintptr_t)w, active != 0);
}
int32_t gr_widget_get_action_active(uint64_t w) {
    return (w && gtk_toggle_button_get_active((GtkWidget *)(uintptr_t)w)) ? 1 : 0;
}

uint64_t gr_popover_new(void) {
    return (uint64_t)(uintptr_t)gtk_popover_new();
}
void gr_popover_set_child(uint64_t pop, uint64_t child) {
    if (pop) gtk_popover_set_child((GtkWidget *)(uintptr_t)pop, (GtkWidget *)(uintptr_t)child);
}
void gr_popover_set_position(uint64_t pop, int32_t pos) {
    if (pop) gtk_popover_set_position((GtkWidget *)(uintptr_t)pop, pos);
}
uint64_t gr_menu_button_new(void) {
    return (uint64_t)(uintptr_t)gtk_menu_button_new();
}
void gr_menu_button_set_popover(uint64_t mb, uint64_t pop) {
    if (mb) gtk_menu_button_set_popover((GtkWidget *)(uintptr_t)mb, (GtkWidget *)(uintptr_t)pop);
}
void gr_menu_button_set_label(uint64_t mb, const uint8_t *p, size_t n) {
    if (!mb) return;
    char *s = gr_str(p, n);
    gtk_menu_button_set_label((GtkWidget *)(uintptr_t)mb, s ? s : "");
    free(s);
}
void gr_popover_popdown(uint64_t pop) {
    if (pop) gtk_popover_popdown((GtkWidget *)(uintptr_t)pop);
}
void gr_menu_button_popup(uint64_t mb) {
    if (mb) gtk_menu_button_popup((GtkWidget *)(uintptr_t)mb);
}
uint64_t gr_overlay_new(void) {
    return (uint64_t)(uintptr_t)gtk_overlay_new();
}
void gr_overlay_set_child(uint64_t ov, uint64_t child) {
    if (ov) gtk_overlay_set_child((GtkWidget *)(uintptr_t)ov, (GtkWidget *)(uintptr_t)child);
}
void gr_overlay_add_overlay(uint64_t ov, uint64_t child) {
    if (ov && child) {
        gtk_overlay_add_overlay((GtkWidget *)(uintptr_t)ov, (GtkWidget *)(uintptr_t)child);
    }
}
void gr_overlay_set_measure_overlay(uint64_t ov, uint64_t child, int32_t measure) {
    if (ov && child) {
        gtk_overlay_set_measure_overlay((GtkWidget *)(uintptr_t)ov,
                                        (GtkWidget *)(uintptr_t)child, measure != 0);
    }
}
uint64_t gr_stack_new(void) {
    return (uint64_t)(uintptr_t)gtk_stack_new();
}
void gr_stack_add_named(uint64_t stack, uint64_t child, const uint8_t *p, size_t n) {
    if (!stack || !child) return;
    char *s = gr_str(p, n);
    gtk_stack_add_named((GtkWidget *)(uintptr_t)stack, (GtkWidget *)(uintptr_t)child, s ? s : "");
    free(s);
}
void gr_stack_set_visible_child_name(uint64_t stack, const uint8_t *p, size_t n) {
    if (!stack) return;
    char *s = gr_str(p, n);
    gtk_stack_set_visible_child_name((GtkWidget *)(uintptr_t)stack, s ? s : "");
    free(s);
}
void gr_widget_detach(uint64_t w) {
    if (!w) return;
    GtkWidget *x = (GtkWidget *)(uintptr_t)w;
    if (gtk_widget_get_parent(x)) {
        /* Blood handles widgets as raw pointers: keep one keep-alive ref so
           unparenting never finalizes a widget that is about to be reattached. */
        if (!g_object_get_data((gpointer)x, "gr-keepalive")) {
            g_object_ref(x);
            g_object_set_data((gpointer)x, "gr-keepalive", (gpointer)1);
        }
        gtk_widget_unparent(x);
    }
}
void gr_popover_set_action_active(uint64_t pop, const uint8_t *act, size_t an, int32_t active) {
    if (!pop) return;
    char *a = gr_str(act, an);
    if (!a) return;
    for (GtkWidget *ch = gtk_widget_get_first_child((GtkWidget *)(uintptr_t)pop); ch;
         ch = gtk_widget_get_next_sibling(ch)) {
        const char *tag = (const char *)g_object_get_data((gpointer)ch, "gr-action");
        if (tag && strcmp(tag, a) == 0) {
            gtk_toggle_button_set_active(ch, active != 0);
            break;
        }
    }
    free(a);
}
void gr_popover_set_action_label(uint64_t pop, const uint8_t *act, size_t an,
                                 const uint8_t *label, size_t ln) {
    if (!pop) return;
    char *a = gr_str(act, an);
    char *l = gr_str(label, ln);
    if (a && l) {
        for (GtkWidget *ch = gtk_widget_get_first_child((GtkWidget *)(uintptr_t)pop); ch;
             ch = gtk_widget_get_next_sibling(ch)) {
            const char *tag = (const char *)g_object_get_data((gpointer)ch, "gr-action");
            if (tag && strcmp(tag, a) == 0) {
                gtk_button_set_label(ch, l);
                break;
            }
        }
    }
    free(a);
    free(l);
}

uint64_t gr_revealer_new(void) {
    return (uint64_t)(uintptr_t)gtk_revealer_new();
}
void gr_revealer_set_child(uint64_t rev, uint64_t child) {
    if (rev) gtk_revealer_set_child((GtkWidget *)(uintptr_t)rev, (GtkWidget *)(uintptr_t)child);
}
void gr_revealer_set_reveal_child(uint64_t rev, int32_t reveal) {
    if (rev) gtk_revealer_set_reveal_child((GtkWidget *)(uintptr_t)rev, reveal != 0);
}
int32_t gr_revealer_get_reveal_child(uint64_t rev) {
    return (rev && gtk_revealer_get_reveal_child((GtkWidget *)(uintptr_t)rev)) ? 1 : 0;
}
uint64_t gr_scrolled_window_new(void) {
    GtkWidget *w = gtk_scrolled_window_new();
    if (w) gtk_widget_set_vexpand(w, 1);
    return (uint64_t)(uintptr_t)w;
}
void gr_scrolled_window_set_child(uint64_t sw, uint64_t child) {
    if (sw) gtk_scrolled_window_set_child((GtkWidget *)(uintptr_t)sw, (GtkWidget *)(uintptr_t)child);
}
void gr_scrolled_window_set_policy(uint64_t sw, int32_t h, int32_t v) {
    if (sw) gtk_scrolled_window_set_policy((GtkWidget *)(uintptr_t)sw, h, v);
}
void gr_scrolled_set_natural_height(uint64_t sw, int32_t max_height) {
    if (!sw) return;
    GtkWidget *s = (GtkWidget *)(uintptr_t)sw;
    gtk_scrolled_window_set_propagate_natural_height(s, 1);
    gtk_scrolled_window_set_max_content_height(s, max_height);
}
void gr_scrolled_set_propagate_natural_width(uint64_t sw, int32_t prop) {
    if (!sw) return;
    gtk_scrolled_window_set_propagate_natural_width((GtkWidget *)(uintptr_t)sw, prop != 0);
}
void gr_scrolled_set_max_content_width(uint64_t sw, int32_t max_width) {
    if (!sw) return;
    gtk_scrolled_window_set_max_content_width((GtkWidget *)(uintptr_t)sw, max_width);
}

uint64_t gr_entry_new(void) {
    return (uint64_t)(uintptr_t)gtk_entry_new();
}
void gr_entry_set_text(uint64_t entry, const uint8_t *p, size_t n) {
    if (!entry) return;
    char *s = gr_str(p, n);
    gtk_editable_set_text((GtkWidget *)(uintptr_t)entry, s ? s : "");
    free(s);
}
size_t gr_entry_get_text(uint64_t entry, uint8_t *out, size_t cap) {
    if (!entry) return 0u;
    return gr_copy_out(gtk_editable_get_text((GtkWidget *)(uintptr_t)entry), out, cap);
}
void gr_search_entry_set_placeholder(uint64_t entry, const uint8_t *p, size_t n) {
    if (!entry) return;
    char *s = gr_str(p, n);
    gtk_search_entry_set_placeholder_text((GtkWidget *)(uintptr_t)entry, s ? s : NULL);
    free(s);
}
void gr_entry_set_placeholder(uint64_t entry, const uint8_t *p, size_t n) {
    if (!entry) return;
    char *s = gr_str(p, n);
    gtk_entry_set_placeholder_text((GtkWidget *)(uintptr_t)entry, s ? s : NULL);
    free(s);
}
void gr_entry_connect_changed(uint64_t entry, uint32_t slot) {
    if (entry) g_signal_connect_data((gpointer)(uintptr_t)entry, "changed",
                                     (GCallback)gr_entry_changed_cb, (gpointer)(uintptr_t)slot, NULL, 0);
}
void gr_entry_connect_activate(uint64_t entry, uint32_t slot) {
    if (entry) g_signal_connect_data((gpointer)(uintptr_t)entry, "activate",
                                     (GCallback)gr_entry_activate_cb, (gpointer)(uintptr_t)slot, NULL, 0);
}
void gr_widget_connect_click(uint64_t w, uint32_t slot) {
    if (w) g_signal_connect_data((gpointer)(uintptr_t)w, "clicked",
                                 (GCallback)gr_slot_click_cb, (gpointer)(uintptr_t)slot, NULL, 0);
}

void gr_widget_set_visible(uint64_t w, int32_t vis) {
    if (w) gtk_widget_set_visible((GtkWidget *)(uintptr_t)w, vis != 0);
}
int32_t gr_widget_get_visible(uint64_t w) {
    return (w && gtk_widget_get_visible((GtkWidget *)(uintptr_t)w)) ? 1 : 0;
}
int32_t gr_widget_get_mapped(uint64_t w) {
    return (w && gtk_widget_get_mapped((GtkWidget *)(uintptr_t)w)) ? 1 : 0;
}
void gr_widget_set_sensitive(uint64_t w, int32_t sens) {
    if (w) gtk_widget_set_sensitive((GtkWidget *)(uintptr_t)w, sens != 0);
}
void gr_widget_grab_focus(uint64_t w) {
    if (w) gtk_widget_grab_focus((GtkWidget *)(uintptr_t)w);
}
void gr_widget_add_css_class(uint64_t w, const uint8_t *p, size_t n) {
    if (!w) return;
    char *s = gr_str(p, n);
    if (s) gtk_widget_add_css_class((GtkWidget *)(uintptr_t)w, s);
    free(s);
}
void gr_widget_remove_css_class(uint64_t w, const uint8_t *p, size_t n) {
    if (!w) return;
    char *s = gr_str(p, n);
    if (s) gtk_widget_remove_css_class((GtkWidget *)(uintptr_t)w, s);
    free(s);
}
void gr_widget_set_margins(uint64_t w, int32_t top, int32_t bottom, int32_t start, int32_t end) {
    if (!w) return;
    GtkWidget *x = (GtkWidget *)(uintptr_t)w;
    gtk_widget_set_margin_top(x, top);
    gtk_widget_set_margin_bottom(x, bottom);
    gtk_widget_set_margin_start(x, start);
    gtk_widget_set_margin_end(x, end);
}
void gr_widget_set_expand(uint64_t w, int32_t h, int32_t v) {
    if (!w) return;
    gtk_widget_set_hexpand((GtkWidget *)(uintptr_t)w, h != 0);
    gtk_widget_set_vexpand((GtkWidget *)(uintptr_t)w, v != 0);
}
void gr_widget_set_align(uint64_t w, int32_t h, int32_t v) {
    if (!w) return;
    gtk_widget_set_halign((GtkWidget *)(uintptr_t)w, h);
    gtk_widget_set_valign((GtkWidget *)(uintptr_t)w, v);
}
void gr_widget_set_size_request(uint64_t w, int32_t width, int32_t height) {
    if (w) gtk_widget_set_size_request((GtkWidget *)(uintptr_t)w, width, height);
}
int32_t gr_widget_get_width(uint64_t w) {
    return w ? gtk_widget_get_width((GtkWidget *)(uintptr_t)w) : 0;
}
int32_t gr_widget_get_height(uint64_t w) {
    return w ? gtk_widget_get_height((GtkWidget *)(uintptr_t)w) : 0;
}
void gr_paned_set_orientation(uint64_t paned, int32_t vertical) {
    if (paned) gtk_orientable_set_orientation((GtkWidget *)(uintptr_t)paned, vertical ? 1 : 0);
}

uint64_t gr_toast_overlay_new(void) {
    return (uint64_t)(uintptr_t)adw_toast_overlay_new();
}
void gr_toast_overlay_set_child(uint64_t ov, uint64_t child) {
    if (ov) adw_toast_overlay_set_child((AdwToastOverlay *)(uintptr_t)ov, (GtkWidget *)(uintptr_t)child);
}
void gr_toast(uint64_t ov, const uint8_t *p, size_t n, uint32_t timeout_ms) {
    if (!ov) return;
    char *s = gr_str(p, n);
    AdwToast *toast = adw_toast_new(s ? s : "");
    /* AdwToast timeout is in seconds, while Blood passes milliseconds. */
    uint32_t secs = (timeout_ms + 999u) / 1000u;
    if (timeout_ms > 0u && secs == 0u) secs = 1u;
    adw_toast_set_timeout(toast, secs);
    adw_toast_overlay_add_toast((AdwToastOverlay *)(uintptr_t)ov, toast);
    free(s);
}

typedef struct {
    uint64_t ctx;
    char *action;
} GrToastAction;

static void gr_toast_action_cb(AdwToast *toast, gpointer data) {
    (void)toast;
    GrToastAction *a = (GrToastAction *)data;
    if (!a) return;
    gr_emit_ctx(a->ctx, GR_EV_CLICKED, GR_SLOT_ACTION, 0, 0, a->action);
}

static void gr_toast_action_free(gpointer data) {
    GrToastAction *a = (GrToastAction *)data;
    if (!a) return;
    free(a->action);
    free(a);
}

void gr_toast_action(uint64_t ov, const uint8_t *p, size_t n, uint32_t timeout_ms,
                     const uint8_t *label, size_t ln, const uint8_t *action, size_t an) {
    if (!ov) return;
    char *s = gr_str(p, n);
    char *lbl = gr_str(label, ln);
    char *act = gr_str(action, an);
    AdwToast *toast = adw_toast_new(s ? s : "");
    adw_toast_set_timeout(toast, timeout_ms);
    if (lbl && lbl[0]) {
        adw_toast_set_button_label(toast, lbl);
        GrToastAction *a = (GrToastAction *)calloc(1, sizeof(GrToastAction));
        if (a) {
            a->ctx = gr_ctx_of_widget((GtkWidget *)(uintptr_t)ov);
            a->action = act ? strdup(act) : NULL;
            g_signal_connect_data((gpointer)toast, "button-clicked",
                                  (GCallback)gr_toast_action_cb, a,
                                  (void (*)(gpointer))gr_toast_action_free, 0);
        }
    }
    adw_toast_overlay_add_toast((AdwToastOverlay *)(uintptr_t)ov, toast);
    free(s);
    free(lbl);
    free(act);
}

/* ---------------- Source editor ---------------- */

static gboolean gr_emit_ctrl_shortcut(uint64_t ctx, unsigned int keyval, unsigned int state) {
    if ((state & 8u) != 0 || (state & 4u) == 0) return 0;
    unsigned int lower = keyval;
    if (lower >= 'A' && lower <= 'Z') lower += 32u;
    gboolean shift = (state & 1u) != 0;
    int64_t action = 0;
    if (lower == 's') action = shift ? 17 : 15;
    else if (shift && lower == 'd') action = 32;
    else if (!shift && lower == 'd') action = 13;
    else if (!shift && lower == 'f') action = 10;
    else if (!shift && lower == 'h') action = 11;
    else if (!shift && lower == 'p') action = 12;
    else if (!shift && lower == 't') action = 14;
    else if (!shift && lower == 'o') action = 16;
    else if (!shift && lower == 'n') action = 27;
    else if (!shift && lower == 'w') action = 25;
    else if (!shift && lower == 'q') action = 26;
    else if (!shift && lower == 'r') action = 28;
    else if (!shift && keyval == ',') action = 60;
    else if (!shift && lower == 'b') action = 30;
    else if (!shift && lower == 'i') action = 31;
    else if (!shift && lower == 'u') action = 34;
    else if (!shift && lower == ',') action = 60;
    else if (!shift && keyval >= '1' && keyval <= '6') action = 50 + (int64_t)(keyval - '1');
    if (action == 0) return 0;
    gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, action, 0, NULL);
    return 1;
}

static gboolean gr_view_key_cb(GtkEventControllerKey *ctrl, unsigned int keyval,
                               unsigned int keycode, unsigned int state, gpointer data) {
    (void)ctrl; (void)keycode;
    GtkWidget *view = (GtkWidget *)(uintptr_t)data;
    if (!view) return 0;
    uint64_t ctx = gr_ctx_of_widget(view);
    gboolean hemingway = g_object_get_data((gpointer)view, "gr-hemingway") != NULL;
    gboolean ctrl_down = (state & 4u) != 0;
    gboolean shift_down = (state & 1u) != 0;
    gboolean alt_down = (state & 8u) != 0;
    GtkTextBuffer *buf = gtk_text_view_get_buffer((GtkTextView *)(uintptr_t)view);
    GtkTextIter s, e;
    gboolean has_sel = buf ? gtk_text_buffer_get_selection_bounds(buf, &s, &e) : 0;
    if (hemingway) {
        gboolean blocked = 0;
        if (keyval == 0xff08u || keyval == 0xffffu) blocked = 1;
        else if ((keyval == 0xff09u && shift_down) || keyval == 0xfe20u) blocked = 1;
        else if (has_sel) {
            if (keyval == 0xff0du || keyval == 0xff8du) {
                blocked = 1;
            } else if (ctrl_down && (keyval == 'v' || keyval == 'V' || keyval == 'x' || keyval == 'X')) {
                blocked = 1;
            } else if (!ctrl_down && !alt_down && keyval >= 0x20u && keyval != 0x7fu) {
                if (keyval < 0x100u || keyval == 0xff0du || keyval == 0xff8du || keyval == 0xff09u) {
                    blocked = 1;
                }
            }
        }
        if (blocked) {
            gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, 1, 0, NULL);
            return 1;
        }
    }
    /* Clipboard and shortcut combinations fall through to GTK / the
       window shortcut controller. */
    if (ctrl_down || alt_down) return 0;
    /* Editing policy is decided in Blood with the pure helpers in
       editing.blood; consume the key here and let the event loop apply it
       in order (all printable keys are routed the same way so fast typing
       cannot reorder characters around an intercepted one). */
    if (keyval == 0xff0du || keyval == 0xff8du) {
        gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, 21, 0, NULL);
        return 1;
    }
    if (keyval == 0xff09u) {
        gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, shift_down ? 23 : 22, 0, NULL);
        return 1;
    }
    if (keyval == 0xfe20u) {
        gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, 23, 0, NULL);
        return 1;
    }
    if (keyval == 0xff08u) {
        gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, 24, 0, NULL);
        return 1;
    }
    if (keyval >= 0x20u && keyval != 0x7fu && !(keyval >= 0x7fu && keyval < 0xa0u)
        && !(keyval >= 0xff00u && keyval <= 0xfffeu)) {
        gr_gunichar uc = gdk_keyval_to_unicode(keyval);
        if (uc != 0u) {
            char ubuf[8];
            memset(ubuf, 0, sizeof(ubuf));
            int n = g_unichar_to_utf8(uc, ubuf);
            if (n > 0) {
                gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, 20, 0, ubuf);
                return 1;
            }
        }
    }
    return 0;
}

static gboolean gr_window_key_cb(GtkEventControllerKey *ctrl, unsigned int keyval,
                                 unsigned int keycode, unsigned int state, gpointer data) {
    (void)keycode; (void)data;
    GtkWidget *w = gtk_event_controller_get_widget((GtkEventController *)ctrl);
    uint64_t ctx = gr_ctx_of_widget(w);
    if (gr_emit_ctrl_shortcut(ctx, keyval, state)) return 1;
    if (keyval == 0xffc4u && (state & 7u) == 0u) {
        gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, 18, 0, NULL);
        return 1;
    }
    /* F8 toggles Code Mode (reference app.rs: F8). */
    if (keyval == 0xffc7u && (state & 7u) == 0u) {
        gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, 29, 0, NULL);
        return 1;
    }
    if (keyval == 0xffc8u && (state & 7u) == 0u) {
        gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, 19, 0, NULL);
        return 1;
    }
    if (keyval == 0xff1bu) {
        gr_emit_ctx(ctx, GR_EV_PRESS, GR_SLOT_KEY, 2, 0, NULL);
        return 0;
    }
    return 0;
}

static void gr_editor_focus_leave_cb(GtkEventControllerFocus *ctrl, gpointer data) {
    (void)ctrl;
    GtkWidget *view = (GtkWidget *)(uintptr_t)data;
    if (view) {
        gr_emit_ctx(gr_ctx_of_widget(view), GR_EV_VALUE_CHANGED, GR_SLOT_EDITOR_LEAVE, 0, 0, NULL);
    }
}

static void gr_install_key_controller(GtkWidget *view) {
    if (!view) return;
    GtkEventController *ctrl = gtk_event_controller_key_new();
    if (!ctrl) return;
    g_signal_connect_data(ctrl, "key-pressed", (GCallback)gr_view_key_cb, view, NULL, 0);
    gtk_event_controller_set_propagation_phase(ctrl, 1 /* GTK_PHASE_CAPTURE */);
    gtk_widget_add_controller(view, ctrl);
}

uint64_t gr_source_buffer_new(void) {
    GtkSourceBuffer *buf = gtk_source_buffer_new(NULL);
    if (!buf) return 0u;
    GtkTextBuffer *tb = (GtkTextBuffer *)buf;
    gtk_text_buffer_create_tag(tb, "gr-dim", "foreground", "#777777", NULL);
    gtk_text_buffer_create_tag(tb, "gr-search", "background", "#ffe58a", "foreground", "#000000", NULL);
    gtk_text_buffer_create_tag(tb, "md-bold", "weight", 700, NULL);
    gtk_text_buffer_create_tag(tb, "md-italic", "style", 2, NULL);
    gtk_text_buffer_create_tag(tb, "md-strike", "strikethrough", 1, NULL);
    gtk_text_buffer_create_tag(tb, "md-code", "background", "#ececec", "foreground", "#8a1c1c", NULL);
    gtk_text_buffer_create_tag(tb, "md-link-label", "foreground", "#1a5fb4", "underline", 1, NULL);
    gtk_text_buffer_create_tag(tb, "md-dim", "foreground", "#777777", "style", 2, NULL);
    gtk_text_buffer_create_tag(tb, "md-rule", "justification", 2, NULL);
    gtk_text_buffer_create_tag(tb, "md-heading", "weight", 700, NULL);
    gtk_text_buffer_create_tag(tb, "md-quote", "foreground", "#666666", NULL);
    gtk_text_buffer_create_tag(tb, "md-fence", "background", "#f4f4f4", NULL);
    gtk_text_buffer_create_tag(tb, "md-code-str", "foreground", "#0a7d00", NULL);
    gtk_text_buffer_create_tag(tb, "md-code-num", "foreground", "#a15000", NULL);
    gtk_text_buffer_create_tag(tb, "md-code-comment", "foreground", "#777777", "style", 2, NULL);
    gtk_text_buffer_create_tag(tb, "md-code-keyword", "foreground", "#a626a4", "weight", 700, NULL);
    GtkTextTagTable *table = gtk_text_buffer_get_tag_table(tb);
    if (table) {
        int size = gtk_text_tag_table_get_size(table);
        GtkTextTag *search = gtk_text_tag_table_lookup(table, "gr-search");
        if (search && size >= 2) gtk_text_tag_set_priority(search, size - 2);
        GtkTextTag *dim = gtk_text_tag_table_lookup(table, "gr-dim");
        if (dim && size >= 1) gtk_text_tag_set_priority(dim, size - 1);
    }
    /* No GtkSourceView language: in-place markup highlighting below is the
       only Markdown styling, matching the Rust app and avoiding conflicting
       syntax tags. */
    gtk_source_buffer_set_language(buf, NULL);
    GtkSourceStyleScheme *scheme = gtk_source_style_scheme_manager_get_scheme(
        gtk_source_style_scheme_manager_get_default(), "Adwaita");
    if (scheme) gtk_source_buffer_set_style_scheme(buf, scheme);
    g_object_set(buf, "implicit-trailing-newline", 0, NULL);
    g_signal_connect_data(buf, "changed", (GCallback)gr_buffer_changed_cb, NULL, NULL, 0);
    g_signal_connect_data(buf, "notify::cursor-position", (GCallback)gr_buffer_cursor_cb, NULL, NULL, 0);
    return (uint64_t)(uintptr_t)buf;
}

uint64_t gr_source_view_new(uint64_t buf) {
    GtkWidget *view = gtk_source_view_new_with_buffer((GtkSourceBuffer *)(uintptr_t)buf);
    if (!view) return 0u;
    g_object_set(view, "monospace", 1, NULL);
    gtk_source_view_set_show_line_numbers((GtkSourceView *)view, 0);
    gtk_source_view_set_highlight_current_line((GtkSourceView *)view, 0);
    gtk_source_view_set_auto_indent((GtkSourceView *)view, 0);
    gtk_source_view_set_insert_spaces_instead_of_tabs((GtkSourceView *)view, 0);
    gtk_source_view_set_show_right_margin((GtkSourceView *)view, 0);
    gtk_text_view_set_wrap_mode(view, 0);
    gtk_text_view_set_pixels_above_lines(view, 4);
    gtk_text_view_set_pixels_below_lines(view, 4);
    gr_install_key_controller(view);
    GtkEventController *fctrl = gtk_event_controller_focus_new();
    if (fctrl) {
        g_signal_connect_data(fctrl, "leave", (GCallback)gr_editor_focus_leave_cb,
                              (gpointer)(uintptr_t)view, NULL, 0);
        gtk_widget_add_controller(view, fctrl);
    }
    gr_spell_install_view(view, (GtkTextBuffer *)(uintptr_t)buf);
    return (uint64_t)(uintptr_t)view;
}

void gr_buffer_set_ctx(uint64_t buf, uint64_t ctx) {
    if (buf) g_object_set_data((gpointer)(uintptr_t)buf, "gr-ctx", (gpointer)(uintptr_t)ctx);
}

void gr_source_view_set_margins(uint64_t view, int32_t left, int32_t right,
                                int32_t top, int32_t bottom) {
    if (!view) return;
    gtk_text_view_set_left_margin((GtkWidget *)(uintptr_t)view, left);
    gtk_text_view_set_right_margin((GtkWidget *)(uintptr_t)view, right);
    gtk_text_view_set_top_margin((GtkWidget *)(uintptr_t)view, top);
    gtk_text_view_set_bottom_margin((GtkWidget *)(uintptr_t)view, bottom);
}
void gr_source_view_set_options(uint64_t view, int32_t line_numbers, int32_t show_right_margin,
                                int32_t right_margin_pos, int32_t tab_width, int32_t wrap) {
    if (!view) return;
    GtkSourceView *v = (GtkSourceView *)(uintptr_t)view;
    gtk_source_view_set_show_line_numbers(v, line_numbers != 0);
    gtk_source_view_set_show_right_margin(v, show_right_margin != 0);
    gtk_source_view_set_right_margin_position(v, (unsigned int)(right_margin_pos > 0 ? right_margin_pos : 66));
    gtk_source_view_set_tab_width(v, (unsigned int)(tab_width > 0 ? tab_width : 4));
    gtk_text_view_set_wrap_mode((GtkWidget *)v, wrap);
}
void gr_source_view_set_font(uint64_t view, const uint8_t *p, size_t n) {
    if (!view) return;
    char *font = gr_str(p, n);
    if (font) {
        g_object_set((gpointer)(uintptr_t)view, "monospace", 0, NULL);
        char *s = (char *)malloc(strlen(font) + 16u);
        if (s) {
            strcpy(s, "font-family: ");
            strcat(s, font);
            strcat(s, ";");
            GtkWidget *w = (GtkWidget *)(uintptr_t)view;
            g_object_set(w, "monospace", 0, NULL);
            /* Apply font via CSS provider on the widget's display when needed;
               called only with a simple font description. */
            free(s);
        }
        free(font);
    }
}

void gr_buffer_set_text(uint64_t buf, const uint8_t *p, size_t n) {
    if (!buf) return;
    char *s = gr_str(p, n);
    gtk_text_buffer_set_text((GtkTextBuffer *)(uintptr_t)buf, s ? s : "", (int)(s ? strlen(s) : 0u));
    free(s);
}
void gr_buffer_clear_history(uint64_t buf) {
    if (!buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    gtk_text_buffer_begin_irreversible_action(b);
    gtk_text_buffer_end_irreversible_action(b);
}
size_t gr_buffer_get_text(uint64_t buf, uint8_t *out, size_t cap) {
    if (!buf) return 0u;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter start, end;
    gtk_text_buffer_get_bounds(b, &start, &end);
    char *s = gtk_text_iter_get_text(&start, &end);
    size_t n = gr_copy_out(s, out, cap);
    if (s) g_free(s);
    return n;
}
int32_t gr_buffer_get_char_count(uint64_t buf) {
    return buf ? gtk_text_buffer_get_char_count((GtkTextBuffer *)(uintptr_t)buf) : 0;
}
int32_t gr_buffer_get_line_count(uint64_t buf) {
    return buf ? gtk_text_buffer_get_line_count((GtkTextBuffer *)(uintptr_t)buf) : 0;
}
static int32_t gr_cursor_offset(GtkTextBuffer *b) {
    if (!b) return 0;
    GtkTextIter it;
    GtkTextMark *ins = gtk_text_buffer_get_insert(b);
    gtk_text_buffer_get_iter_at_mark(b, &it, ins);
    return gtk_text_iter_get_offset(&it);
}
int32_t gr_buffer_get_cursor(uint64_t buf) {
    if (!buf) return 0;
    return gr_cursor_offset((GtkTextBuffer *)(uintptr_t)buf);
}
int32_t gr_buffer_get_selection_start(uint64_t buf) {
    if (!buf) return 0;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    if (!gtk_text_buffer_get_selection_bounds(b, &s, &e)) return gr_cursor_offset(b);
    return gtk_text_iter_get_offset(&s);
}
int32_t gr_buffer_get_selection_end(uint64_t buf) {
    if (!buf) return 0;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    if (!gtk_text_buffer_get_selection_bounds(b, &s, &e)) return gr_cursor_offset(b);
    return gtk_text_iter_get_offset(&e);
}
int32_t gr_buffer_has_selection(uint64_t buf) {
    if (!buf) return 0;
    GtkTextIter s, e;
    return gtk_text_buffer_get_selection_bounds((GtkTextBuffer *)(uintptr_t)buf, &s, &e) ? 1 : 0;
}
void gr_buffer_set_cursor(uint64_t buf, int32_t offset) {
    if (!buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter it;
    gtk_text_buffer_get_iter_at_offset(b, &it, offset);
    gtk_text_buffer_place_cursor(b, &it);
}
void gr_buffer_select_range(uint64_t buf, int32_t start, int32_t end) {
    if (!buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, start);
    gtk_text_buffer_get_iter_at_offset(b, &e, end);
    gtk_text_buffer_select_range(b, &s, &e);
}
int32_t gr_buffer_replace_range(uint64_t buf, int32_t start, int32_t end,
                                const uint8_t *p, size_t n) {
    if (!buf) return 0;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, start);
    gtk_text_buffer_get_iter_at_offset(b, &e, end);
    char *t = gr_str(p, n);
    gtk_text_buffer_begin_user_action(b);
    gtk_text_buffer_delete(b, &s, &e);
    if (t && t[0]) gtk_text_buffer_insert(b, &s, t, (int)strlen(t));
    gtk_text_buffer_end_user_action(b);
    free(t);
    return gtk_text_iter_get_offset(&s);
}
int32_t gr_buffer_get_line_at_cursor(uint64_t buf) {
    if (!buf) return 0;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter it;
    GtkTextMark *ins = gtk_text_buffer_get_insert(b);
    gtk_text_buffer_get_iter_at_mark(b, &it, ins);
    return gtk_text_iter_get_line(&it);
}
int32_t gr_buffer_get_column_at_cursor(uint64_t buf) {
    if (!buf) return 0;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter it;
    GtkTextMark *ins = gtk_text_buffer_get_insert(b);
    gtk_text_buffer_get_iter_at_mark(b, &it, ins);
    return gtk_text_iter_get_line_offset(&it);
}
size_t gr_buffer_get_line_text(uint64_t buf, int32_t line, uint8_t *out, size_t cap) {
    if (!buf) return 0u;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, 0);
    gtk_text_iter_set_line(&s, line);
    e = s;
    if (!gtk_text_iter_ends_line(&e)) gtk_text_iter_forward_to_line_end(&e);
    char *t = gtk_text_iter_get_text(&s, &e);
    size_t n = gr_copy_out(t, out, cap);
    if (t) g_free(t);
    return n;
}
void gr_buffer_replace_line(uint64_t buf, int32_t line, const uint8_t *p, size_t n) {
    if (!buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, 0);
    gtk_text_iter_set_line(&s, line);
    e = s;
    if (!gtk_text_iter_ends_line(&e)) gtk_text_iter_forward_to_line_end(&e);
    char *t = gr_str(p, n);
    gtk_text_buffer_begin_user_action(b);
    gtk_text_buffer_delete(b, &s, &e);
    if (t && t[0]) gtk_text_buffer_insert(b, &s, t, (int)strlen(t));
    gtk_text_buffer_end_user_action(b);
    free(t);
}
void gr_buffer_delete_line(uint64_t buf, int32_t line) {
    if (!buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, 0);
    gtk_text_iter_set_line(&s, line);
    gtk_text_buffer_get_iter_at_offset(b, &e, 0);
    if (line + 1 < gtk_text_buffer_get_line_count(b)) {
        gtk_text_iter_set_line(&e, line + 1);
    } else {
        gtk_text_buffer_get_end_iter(b, &e);
    }
    gtk_text_buffer_begin_user_action(b);
    gtk_text_buffer_delete(b, &s, &e);
    gtk_text_buffer_end_user_action(b);
}
void gr_buffer_set_cursor_line_col(uint64_t buf, int32_t line, int32_t col) {
    if (!buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter it;
    gtk_text_buffer_get_iter_at_offset(b, &it, 0);
    gtk_text_iter_set_line(&it, line);
    if (col > 0) gtk_text_iter_forward_chars(&it, col);
    gtk_text_buffer_place_cursor(b, &it);
}
int32_t gr_buffer_undo(uint64_t buf) {
    return (buf && gtk_text_buffer_undo((GtkTextBuffer *)(uintptr_t)buf)) ? 1 : 0;
}
int32_t gr_buffer_redo(uint64_t buf) {
    return (buf && gtk_text_buffer_redo((GtkTextBuffer *)(uintptr_t)buf)) ? 1 : 0;
}
void gr_buffer_begin_user_action(uint64_t buf) {
    if (buf) gtk_text_buffer_begin_user_action((GtkTextBuffer *)(uintptr_t)buf);
}
void gr_buffer_end_user_action(uint64_t buf) {
    if (buf) gtk_text_buffer_end_user_action((GtkTextBuffer *)(uintptr_t)buf);
}
void gr_buffer_apply_tag_range(uint64_t buf, const uint8_t *tag, size_t n,
                               int32_t start, int32_t end) {
    if (!buf || end <= start) return;
    char *name = gr_str(tag, n);
    if (!name) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, start);
    gtk_text_buffer_get_iter_at_offset(b, &e, end);
    gtk_text_buffer_apply_tag_by_name(b, name, &s, &e);
    free(name);
}
static void gr_remove_tags_named(uint64_t buf, const char *const *names, size_t count) {
    if (!buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    gtk_text_buffer_get_bounds(b, &s, &e);
    for (size_t i = 0; i < count; i++) {
        gtk_text_buffer_remove_tag_by_name(b, names[i], &s, &e);
    }
}
void gr_buffer_clear_markup(uint64_t buf) {
    static const char *const names[] = {
        "md-bold", "md-italic", "md-strike", "md-code", "md-link-label",
        "md-dim", "md-rule", "md-heading", "md-quote", "md-fence",
        "md-code-str", "md-code-num", "md-code-comment", "md-code-keyword"
    };
    gr_remove_tags_named(buf, names, sizeof(names) / sizeof(names[0]));
}
static const char *const gr_md_tag_names[] = {
    "md-bold", "md-italic", "md-strike", "md-code", "md-link-label",
    "md-dim", "md-rule", "md-heading", "md-quote", "md-fence",
    "md-code-str", "md-code-num", "md-code-comment", "md-code-keyword"
};
void gr_buffer_clear_markup_line(uint64_t buf, int32_t line) {
    if (!buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    if (line < 0) line = 0;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, 0);
    gtk_text_iter_set_line(&s, line);
    e = s;
    if (!gtk_text_iter_ends_line(&e)) gtk_text_iter_forward_to_line_end(&e);
    for (size_t i = 0; i < sizeof(gr_md_tag_names) / sizeof(gr_md_tag_names[0]); i++) {
        gtk_text_buffer_remove_tag_by_name(b, gr_md_tag_names[i], &s, &e);
    }
}
void gr_buffer_apply_tag_line(uint64_t buf, const uint8_t *tag, size_t n,
                              int32_t line, int32_t start_col, int32_t end_col) {
    if (!buf || end_col <= start_col) return;
    char *name = gr_str(tag, n);
    if (!name) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, 0);
    gtk_text_iter_set_line(&s, line);
    if (start_col > 0) gtk_text_iter_forward_chars(&s, start_col);
    e = s;
    gtk_text_iter_forward_chars(&e, end_col - start_col);
    gtk_text_buffer_apply_tag_by_name(b, name, &s, &e);
    free(name);
}
void gr_buffer_apply_tag_whole_line(uint64_t buf, const uint8_t *tag, size_t n, int32_t line) {
    if (!buf) return;
    char *name = gr_str(tag, n);
    if (!name) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, 0);
    gtk_text_iter_set_line(&s, line);
    e = s;
    if (!gtk_text_iter_ends_line(&e)) gtk_text_iter_forward_to_line_end(&e);
    gtk_text_buffer_apply_tag_by_name(b, name, &s, &e);
    free(name);
}

void gr_buffer_clear_search(uint64_t buf) {
    static const char *const names[] = { "gr-search" };
    gr_remove_tags_named(buf, names, 1);
}
void gr_buffer_dim_outside(uint64_t buf, int32_t start, int32_t end, int32_t active) {
    if (!buf) return;
    static const char *const names[] = { "gr-dim" };
    gr_remove_tags_named(buf, names, 1);
    if (!active) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    int total = gtk_text_buffer_get_char_count(b);
    if (start > 0 && total > 0) {
        int hi = start > total ? total : start;
        GtkTextIter s, e;
        gtk_text_buffer_get_iter_at_offset(b, &s, 0);
        gtk_text_buffer_get_iter_at_offset(b, &e, hi);
        gtk_text_buffer_apply_tag_by_name(b, "gr-dim", &s, &e);
    }
    if (end < total) {
        int lo = end < 0 ? 0 : end;
        GtkTextIter s, e;
        gtk_text_buffer_get_iter_at_offset(b, &s, lo);
        gtk_text_buffer_get_iter_at_offset(b, &e, total);
        gtk_text_buffer_apply_tag_by_name(b, "gr-dim", &s, &e);
    }
}
void gr_source_view_set_hemingway(uint64_t view, int32_t enabled) {
    if (!view) return;
    g_object_set_data((gpointer)(uintptr_t)view, "gr-hemingway",
                      enabled ? (gpointer)(uintptr_t)view : NULL);
}
typedef struct { GtkWidget *w; int base; int step; } GrShake;
static gboolean gr_shake_tick(gpointer data) {
    GrShake *s = (GrShake *)data;
    static const int offsets[5] = { 5, 0, 5, 0, 0 };
    if (!s) return 0;
    if (s->step >= 5) {
        gtk_widget_set_margin_start(s->w, s->base);
        free(s);
        return 0;
    }
    gtk_widget_set_margin_start(s->w, s->base + offsets[s->step]);
    s->step++;
    return 1;
}
void gr_widget_shake(uint64_t widget) {
    if (!widget) return;
    GtkWidget *w = (GtkWidget *)(uintptr_t)widget;
    GrShake *s = (GrShake *)malloc(sizeof(GrShake));
    if (!s) return;
    s->w = w;
    s->base = gtk_widget_get_margin_start(w);
    s->step = 0;
    g_timeout_add(30u, gr_shake_tick, s);
}
void gr_buffer_dim_range(uint64_t buf, int32_t start, int32_t end, int32_t dim) {
    if (!buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter s, all_s, all_e;
    gtk_text_buffer_get_bounds(b, &all_s, &all_e);
    gtk_text_buffer_remove_tag_by_name(b, "gr-dim", &all_s, &all_e);
    if (dim && end > start) {
        gtk_text_buffer_get_iter_at_offset(b, &s, start);
        GtkTextIter e;
        gtk_text_buffer_get_iter_at_offset(b, &e, end);
        gtk_text_buffer_apply_tag_by_name(b, "gr-dim", &s, &e);
    }
}
void gr_view_scroll_to_cursor(uint64_t view, uint64_t buf) {
    if (!view || !buf) return;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter it;
    GtkTextMark *ins = gtk_text_buffer_get_insert(b);
    gtk_text_buffer_get_iter_at_mark(b, &it, ins);
    gtk_text_view_scroll_to_iter((GtkWidget *)(uintptr_t)view, &it, 0.08, 1, 0.5, 0.5);
}

/* ---------------- WebKit preview ---------------- */

/* WebKitPolicyDecisionType: NAVIGATION_ACTION = 0. Web links open in the
   external browser; the preview never navigates itself. */
static int gr_web_decide_policy_cb(WebKitWebView *wv, WebKitPolicyDecision *decision,
                                   int decision_type, gpointer data) {
    (void)wv; (void)data;
    if (!decision || decision_type != 0) return 0;
    WebKitNavigationAction *action = webkit_navigation_policy_decision_get_navigation_action(decision);
    if (!action) return 0;
    WebKitURIRequest *req = webkit_navigation_action_get_request(action);
    const char *uri = req ? webkit_uri_request_get_uri(req) : NULL;
    if (!uri) return 0;
    if (strncmp(uri, "http://", 7) == 0 || strncmp(uri, "https://", 8) == 0
        || strncmp(uri, "ftp://", 6) == 0 || strncmp(uri, "mailto:", 7) == 0) {
        GError *err = NULL;
        g_app_info_launch_default_for_uri(uri, NULL, &err);
        if (err) g_error_free(err);
        webkit_policy_decision_ignore(decision);
        return 1;
    }
    return 0;
}

uint64_t gr_web_view_new(void) {
    GtkWidget *w = webkit_web_view_new();
    if (!w) return 0u;
    WebKitSettings *settings = webkit_settings_new();
    webkit_settings_set_enable_javascript(settings, 0);
    webkit_settings_set_auto_load_images(settings, 1);
    webkit_settings_set_allow_file_access_from_file_urls(settings, 0);
    webkit_settings_set_enable_developer_extras(settings, 0);
    webkit_web_view_set_settings((WebKitWebView *)w, settings);
    g_object_unref(settings);
    g_signal_connect_data((gpointer)w, "decide-policy",
                          (GCallback)gr_web_decide_policy_cb, NULL, NULL, 0);
    return (uint64_t)(uintptr_t)w;
}
void gr_web_view_set_security(uint64_t web, int32_t allow_js, int32_t allow_local_files) {
    if (!web) return;
    WebKitSettings *s = webkit_web_view_get_settings((WebKitWebView *)(uintptr_t)web);
    if (!s) return;
    webkit_settings_set_enable_javascript(s, allow_js != 0);
    webkit_settings_set_allow_file_access_from_file_urls(s, allow_local_files != 0);
}
void gr_web_view_load_html(uint64_t web, const uint8_t *p, size_t n) {
    if (!web) return;
    char *html = gr_str(p, n);
    webkit_web_view_load_html((WebKitWebView *)(uintptr_t)web, html ? html : "", NULL);
    free(html);
}
void gr_web_view_load_html_base(uint64_t web, const uint8_t *p, size_t n,
                                const uint8_t *base, size_t base_n) {
    if (!web) return;
    char *html = gr_str(p, n);
    char *uri = gr_str(base, base_n);
    webkit_web_view_load_html((WebKitWebView *)(uintptr_t)web, html ? html : "",
                              (uri && uri[0]) ? uri : NULL);
    free(html);
    free(uri);
}
void gr_web_view_reload(uint64_t web) {
    if (web) webkit_web_view_reload((WebKitWebView *)(uintptr_t)web);
}

void gr_web_view_load_uri(uint64_t web, const uint8_t *p, size_t n) {
    if (!web) return;
    char *uri = gr_str(p, n);
    if (uri && uri[0]) webkit_web_view_load_uri((WebKitWebView *)(uintptr_t)web, uri);
    free(uri);
}
void gr_web_view_set_zoom(uint64_t web, double zoom) {
    if (web) webkit_web_view_set_zoom_level((WebKitWebView *)(uintptr_t)web, zoom);
}
uint64_t gr_picture_new_from_file(const uint8_t *p, size_t n) {
    char *path = gr_str(p, n);
    if (!path) return 0u;
    FILE *f = fopen(path, "rb");
    if (!f) { free(path); return 0u; }
    fclose(f);
    GtkWidget *pic = gtk_picture_new_for_filename(path);
    free(path);
    if (!pic) return 0u;
    gtk_picture_set_can_shrink(pic, 1);
    gtk_widget_set_hexpand(pic, 1);
    gtk_widget_set_vexpand(pic, 1);
    return (uint64_t)(uintptr_t)pic;
}

/* ---- Popover anchored to the editor (peek) and generic text helpers ----- */

uint64_t gr_popover_new_anchored(uint64_t parent, int32_t x, int32_t y, int32_t w, int32_t h) {
    if (!parent) return 0u;
    GtkWidget *pop = gtk_popover_new();
    if (!pop) return 0u;
    gtk_widget_set_parent(pop, (GtkWidget *)(uintptr_t)parent);
    struct { int x, y, width, height; } rect = {x, y, w, h};
    gtk_popover_set_pointing_to(pop, &rect);
    return (uint64_t)(uintptr_t)pop;
}
void gr_popover_popup(uint64_t pop) {
    if (pop) gtk_popover_popup((GtkWidget *)(uintptr_t)pop);
}
static void gr_popover_closed_cb(gpointer pop, gpointer data) {
    gr_emit_ctx(gr_ctx_of_widget((GtkWidget *)(uintptr_t)pop), GR_EV_SIGNAL,
                (uint32_t)(uintptr_t)data, (int64_t)(uintptr_t)pop, 0, NULL);
}
void gr_popover_connect_closed(uint64_t pop, uint32_t slot) {
    if (!pop) return;
    g_signal_connect_data((gpointer)(uintptr_t)pop, "closed",
                          (GCallback)gr_popover_closed_cb,
                          (gpointer)(uintptr_t)slot, NULL, 0);
}

void gr_label_set_wrap_mode(uint64_t lbl, int32_t mode) {
    if (!lbl) return;
    gtk_label_set_wrap((GtkWidget *)(uintptr_t)lbl, 1);
    gtk_label_set_wrap_mode((GtkWidget *)(uintptr_t)lbl, mode);
}
void gr_label_set_selectable(uint64_t lbl, int32_t sel) {
    if (!lbl) return;
    gtk_label_set_selectable((GtkWidget *)(uintptr_t)lbl, sel != 0);
}
int32_t gr_view_cursor_rect(uint64_t view, uint64_t buf, int32_t *ox, int32_t *oy,
                            int32_t *ow, int32_t *oh) {
    if (!view || !buf) return 0;
    GtkTextView *tv = (GtkTextView *)(uintptr_t)view;
    GtkTextBuffer *b = (GtkTextBuffer *)(uintptr_t)buf;
    GtkTextIter it;
    GtkTextMark *ins = gtk_text_buffer_get_insert(b);
    gtk_text_buffer_get_iter_at_mark(b, &it, ins);
    struct { int x, y, width, height; } rect = {0, 0, 0, 0};
    gtk_text_view_get_iter_location(tv, &it, &rect);
    int wx = 0, wy = 0;
    gtk_text_view_buffer_to_window_coords(tv, 1 /* WIDGET */, rect.x, rect.y, &wx, &wy);
    if (ox) *ox = wx;
    if (oy) *oy = wy;
    if (ow) *ow = rect.width > 0 ? rect.width : 12;
    if (oh) *oh = rect.height > 0 ? rect.height : 18;
    return 1;
}

/* ---- Peek: dictionary lookup (worker thread) and LaTeX rendering --------- */

static int gr_dict_lookup_sync(const char *word, char *out, size_t cap) {
    if (!word || !out || cap == 0u) return -1;
    out[0] = 0;
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    struct addrinfo *res = NULL;
    if (getaddrinfo("dict.org", "2626", &hints, &res) != 0 || !res) return -1;
    int fd = -1;
    for (struct addrinfo *ai = res; ai && fd < 0; ai = ai->ai_next) {
        int sk = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (sk < 0) continue;
        struct timeval tv;
        tv.tv_sec = 4; tv.tv_usec = 0;
        setsockopt(sk, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(sk, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        if (connect(sk, ai->ai_addr, ai->ai_addrlen) == 0) fd = sk;
        else close(sk);
    }
    freeaddrinfo(res);
    if (fd < 0) return -1;
    FILE *fp = fdopen(fd, "r");
    if (!fp) { close(fd); return -1; }
    char line[4096];
    if (!fgets(line, sizeof(line), fp)) { fclose(fp); return -1; }
    if (strncmp(line, "220-", 4) == 0) {
        int ok = 0;
        while (fgets(line, sizeof(line), fp)) {
            if (strncmp(line, "220 ", 4) == 0) { ok = 1; break; }
        }
        if (!ok) { fclose(fp); return -1; }
    } else if (strncmp(line, "220 ", 4) != 0) {
        fclose(fp);
        return -1;
    }
    char req[512];
    int rn = snprintf(req, sizeof(req), "CLIENT griffel 1.0\r\nDEFINE wn %s\r\n", word);
    if (rn <= 0 || send(fd, req, (size_t)rn, 0) != rn) { fclose(fp); return -1; }
    size_t used = 0;
    int status_ok = 0;
    int had_552 = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "220", 3) == 0) continue;
        size_t ll = strlen(line);
        if (used + ll + 1u < cap) {
            memcpy(out + used, line, ll);
            used += ll;
            out[used] = 0;
        }
        if (strncmp(line, "552", 3) == 0) { had_552 = 1; status_ok = 1; break; }
        if (strncmp(line, "250", 3) == 0) { status_ok = 1; break; }
        if (line[0] == '5' || line[0] == '4') { break; }
    }
    fclose(fp);
    if (!status_ok && !had_552) return -1;
    return (int)used;
}

typedef struct { uint32_t slot; char *word; } GrDictJob;

static void *gr_dict_thread(void *arg) {
    GrDictJob *job = (GrDictJob *)arg;
    char *buf = (char *)malloc(60000u);
    int n = buf ? gr_dict_lookup_sync(job->word, buf, 60000u) : -1;
    if (n < 0) {
        blood_gobj_push_event(GR_EV_VALUE_CHANGED, job->slot, -1, 0, NULL, 0);
    } else {
        blood_gobj_push_event(GR_EV_VALUE_CHANGED, job->slot, 0, n, buf, (size_t)n);
    }
    free(buf);
    free(job->word);
    free(job);
    g_main_context_wakeup(NULL);
    return NULL;
}

void gr_dict_lookup_async(uint32_t slot, const uint8_t *p, size_t n) {
    GrDictJob *job = (GrDictJob *)malloc(sizeof(GrDictJob));
    if (!job) return;
    job->slot = slot;
    job->word = gr_str(p, n);
    if (!job->word) { free(job); return; }
    pthread_t th;
    if (pthread_create(&th, NULL, gr_dict_thread, job) == 0) {
        pthread_detach(th);
    } else {
        free(job->word);
        free(job);
    }
}

static int gr_tool_in_path(const char *name) {
    const char *path = getenv("PATH");
    if (!path) return 0;
    char buf[4096];
    const char *p = path;
    while (*p) {
        const char *c = strchr(p, ':');
        size_t len = c ? (size_t)(c - p) : strlen(p);
        if (len > 0 && len < sizeof(buf) - 64) {
            memcpy(buf, p, len);
            buf[len] = '/';
            snprintf(buf + len + 1, sizeof(buf) - len - 1, "%s", name);
            if (access(buf, X_OK) == 0) return 1;
        }
        if (!c) break;
        p = c + 1;
    }
    return 0;
}

static int gr_run_tool(char *const argv[], const char *cwd) {
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        if (cwd) {
            if (chdir(cwd) != 0) _exit(126);
        }
        int devnull = open("/dev/null", O_RDWR);
        if (devnull >= 0) {
            dup2(devnull, 1);
            dup2(devnull, 2);
            close(devnull);
        }
        execvp(argv[0], argv);
        _exit(127);
    }
    int status = 0;
    if (waitpid(pid, &status, 0) < 0) return -1;
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    return -1;
}

int32_t gr_peek_math_picture(const uint8_t *p, size_t n, int32_t display,
                             uint64_t *out_widget) {
    if (out_widget) *out_widget = 0u;
    if (!gr_tool_in_path("latex") || !gr_tool_in_path("dvipng")) return 1;
    char *formula = gr_str(p, n);
    if (!formula) return 2;
    char dir[] = "/tmp/griffel-peek-XXXXXX";
    if (!mkdtemp(dir)) { free(formula); return 2; }
    char texpath[512], dvi[512], png[512];
    snprintf(texpath, sizeof(texpath), "%s/formula.tex", dir);
    snprintf(dvi, sizeof(dvi), "%s/formula.dvi", dir);
    snprintf(png, sizeof(png), "%s/formula.png", dir);
    FILE *f = fopen(texpath, "wb");
    if (!f) { free(formula); return 2; }
    fprintf(f, "\\documentclass{article}\n\\usepackage{amsmath}\n\\pagestyle{empty}\n");
    fprintf(f, "\\begin{document}\n%s%s%s\n\\end{document}\n",
            display ? "\\[" : "$", formula, display ? "\\]" : "$");
    fclose(f);
    char *latex_argv[] = { (char *)"latex", (char *)"-interaction=nonstopmode",
                           (char *)"-halt-on-error", texpath, NULL };
    int rc = gr_run_tool(latex_argv, dir);
    if (rc != 0) {
        unlink(texpath); unlink(dvi); unlink(png); rmdir(dir); free(formula);
        return rc == 127 ? 1 : 2;
    }
    char *dvipng_argv[] = { (char *)"dvipng", (char *)"-T", (char *)"tight",
                            (char *)"--truecolor", (char *)"-bg", (char *)"Transparent",
                            (char *)"-o", png, dvi, NULL };
    rc = gr_run_tool(dvipng_argv, dir);
    if (rc != 0) {
        unlink(texpath); unlink(dvi); unlink(png); rmdir(dir); free(formula);
        return rc == 127 ? 1 : 2;
    }
    GError *err = NULL;
    gpointer texture = gdk_texture_new_from_filename(png, &err);
    if (err) { g_error_free(err); err = NULL; }
    int32_t result = 2;
    if (texture) {
        GtkWidget *pic = gtk_picture_new();
        if (pic) {
            gtk_picture_set_paintable(pic, texture);
            gtk_picture_set_can_shrink(pic, 1);
            if (out_widget) *out_widget = (uint64_t)(uintptr_t)pic;
            result = 0;
        }
        g_object_unref(texture);
    }
    /* Clean temp formula files; the texture is already loaded. */
    unlink(texpath); unlink(dvi); unlink(png); rmdir(dir);
    free(formula);
    return result;
}

/* ---------------- Optional libspelling (runtime-loaded) ---------------- */

typedef struct {
    void *module;
    void *(*provider_get_default)(void);
    const char *(*provider_get_default_code)(void *provider);
    int (*provider_supports_language)(void *provider, const char *language);
    void *(*provider_list_languages)(void *provider);
    const char *(*language_get_code)(void *language);
    void *(*checker_new)(void *provider, const char *language);
    void *(*adapter_new)(void *buffer, void *checker);
    void (*adapter_set_enabled)(void *adapter, int enabled);
    int (*adapter_get_enabled)(void *adapter);
    const char *(*adapter_get_language)(void *adapter);
    void (*adapter_set_language)(void *adapter, const char *language);
    void *(*adapter_get_menu_model)(void *adapter);
    void (*adapter_update_corrections)(void *adapter);
    void *(*adapter_get_tag)(void *adapter);
    char **(*checker_list_corrections)(void *checker, const char *word);
    int (*checker_check_word)(void *checker, const char *word, long word_len);
    void (*checker_add_word)(void *checker, const char *word);
    void (*checker_ignore_word)(void *checker, const char *word);
} GrSpellApi;

static GrSpellApi gr_spell_api;
static int gr_spell_state = -1;
static void *gr_spell_checker = NULL;
static char gr_spell_default_lang[128] = "en_US";
/* While Blood drives a property change (initial language, file load, header
   toggle), the matching notify callback must not echo an event back. */
static int gr_spell_guard = 0;

static void gr_spell_log_ignore(const char *domain, unsigned int level, const char *message, void *data) {
    (void)domain; (void)level; (void)message; (void)data;
}

static int gr_spell_resolve(void *mod, const char *name, void *out_slot) {
    void *sym = NULL;
    if (!g_module_symbol(mod, name, &sym) || !sym) return 0;
    *(void **)out_slot = sym;
    return 1;
}

static int gr_spell_init_inner(void) {
    const char *disabled = getenv("GRIFFEL_DISABLE_SPELLCHECK");
    if (disabled && disabled[0]) return 0;
    static const char *const names[] = {
        "libspelling-1.so.0", "libspelling-1.so.2", "libspelling-1.so"
    };
    void *mod = NULL;
    for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        mod = g_module_open(names[i], 1 /* G_MODULE_BIND_LAZY */);
        if (mod) break;
    }
    if (!mod) return 0;
    gr_spell_api.module = mod;
    if (!gr_spell_resolve(mod, "spelling_provider_get_default", &gr_spell_api.provider_get_default)) return 0;
    if (!gr_spell_resolve(mod, "spelling_provider_get_default_code", &gr_spell_api.provider_get_default_code)) return 0;
    if (!gr_spell_resolve(mod, "spelling_provider_supports_language", &gr_spell_api.provider_supports_language)) return 0;
    if (!gr_spell_resolve(mod, "spelling_provider_list_languages", &gr_spell_api.provider_list_languages)) return 0;
    if (!gr_spell_resolve(mod, "spelling_language_get_code", &gr_spell_api.language_get_code)) return 0;
    if (!gr_spell_resolve(mod, "spelling_checker_new", &gr_spell_api.checker_new)) return 0;
    if (!gr_spell_resolve(mod, "spelling_text_buffer_adapter_new", &gr_spell_api.adapter_new)) return 0;
    if (!gr_spell_resolve(mod, "spelling_text_buffer_adapter_set_enabled", &gr_spell_api.adapter_set_enabled)) return 0;
    if (!gr_spell_resolve(mod, "spelling_text_buffer_adapter_get_enabled", &gr_spell_api.adapter_get_enabled)) return 0;
    if (!gr_spell_resolve(mod, "spelling_text_buffer_adapter_get_language", &gr_spell_api.adapter_get_language)) return 0;
    /* Menu/language/correction entry points are optional additions: an older
       libspelling without them still gets basic underlining and toggling. */
    gr_spell_resolve(mod, "spelling_text_buffer_adapter_set_language", &gr_spell_api.adapter_set_language);
    gr_spell_resolve(mod, "spelling_text_buffer_adapter_get_menu_model", &gr_spell_api.adapter_get_menu_model);
    gr_spell_resolve(mod, "spelling_text_buffer_adapter_update_corrections", &gr_spell_api.adapter_update_corrections);
    gr_spell_resolve(mod, "spelling_text_buffer_adapter_get_tag", &gr_spell_api.adapter_get_tag);
    gr_spell_resolve(mod, "spelling_checker_list_corrections", &gr_spell_api.checker_list_corrections);
    gr_spell_resolve(mod, "spelling_checker_check_word", &gr_spell_api.checker_check_word);
    gr_spell_resolve(mod, "spelling_checker_add_word", &gr_spell_api.checker_add_word);
    gr_spell_resolve(mod, "spelling_checker_ignore_word", &gr_spell_api.checker_ignore_word);
    void *provider = gr_spell_api.provider_get_default();
    if (!provider) return 0;
    char chosen[128];
    chosen[0] = 0;
    const char *code = gr_spell_api.provider_get_default_code(provider);
    if (code && code[0] && gr_spell_api.provider_supports_language(provider, code)) {
        strncpy(chosen, code, sizeof(chosen) - 1u);
        chosen[sizeof(chosen) - 1u] = 0;
    } else {
        /* The locale default (e.g. pl_PL) may not have a dictionary installed;
           fall back to the first available language instead of silently
           producing a checker that flags nothing. */
        void *langs = gr_spell_api.provider_list_languages(provider);
        if (langs) {
            unsigned int n = g_list_model_get_n_items(langs);
            for (unsigned int i = 0; i < n && !chosen[0]; i++) {
                void *lang = g_list_model_get_item(langs, i);
                if (lang) {
                    const char *lc = gr_spell_api.language_get_code(lang);
                    if (lc && lc[0] && gr_spell_api.provider_supports_language(provider, lc)) {
                        strncpy(chosen, lc, sizeof(chosen) - 1u);
                        chosen[sizeof(chosen) - 1u] = 0;
                    }
                    g_object_unref(lang);
                }
            }
            g_object_unref(langs);
        }
    }
    if (!chosen[0]) strncpy(chosen, "en_US", sizeof(chosen) - 1u);
    chosen[sizeof(chosen) - 1u] = 0;
    strncpy(gr_spell_default_lang, chosen, sizeof(gr_spell_default_lang) - 1u);
    gr_spell_default_lang[sizeof(gr_spell_default_lang) - 1u] = 0;
    void *checker = gr_spell_api.checker_new(provider, chosen);
    if (!checker) return 0;
    gr_spell_checker = checker;
    return 1;
}

static int gr_spell_init(void) {
    if (gr_spell_state != -1) return gr_spell_state;
    gr_spell_state = 0;
    /* Optional backend (libenchant) warns about missing aspell/hspell
       plugins on minimal systems. Keep those warnings quiet and non-fatal
       while probing libspelling, then restore the process fatal mask. */
    g_log_set_handler("libenchant", 16u | 32u | 64u, gr_spell_log_ignore, NULL);
    unsigned int saved_fatal = g_log_set_always_fatal(0u);
    int ok = gr_spell_init_inner();
    g_log_set_always_fatal(saved_fatal);
    gr_spell_state = ok ? 1 : 0;
    return gr_spell_state;
}

static void gr_spell_adapter_destroy(gpointer p) {
    if (p) g_object_unref(p);
}

int32_t gr_spellcheck_available(void) {
    return gr_spell_init() ? 1 : 0;
}

static void gr_spell_lang_notify(gpointer obj, GParamSpec *ps, gpointer ud);
static void gr_spell_enabled_notify(gpointer obj, GParamSpec *ps, gpointer ud);

uint64_t gr_spellcheck_attach(uint64_t buf, int32_t enabled) {
    if (!buf || !gr_spell_init()) return 0u;
    GtkTextBuffer *tb = (GtkTextBuffer *)(uintptr_t)buf;
    void *existing = g_object_get_data((gpointer)tb, "gr-spell-adapter");
    if (existing) {
        gr_spell_api.adapter_set_enabled(existing, enabled != 0);
        return (uint64_t)(uintptr_t)existing;
    }
    unsigned int saved_fatal = g_log_set_always_fatal(0u);
    void *adapter = gr_spell_api.adapter_new((void *)tb, gr_spell_checker);
    if (adapter) {
        /* Make the language submenu's radio reflect the auto-selected default
           and give the adapter an explicit language before the menu opens. */
        if (gr_spell_api.adapter_set_language) {
            gr_spell_guard = 1;
            gr_spell_api.adapter_set_language(adapter, gr_spell_default_lang);
            gr_spell_guard = 0;
        }
        gr_spell_api.adapter_set_enabled(adapter, enabled != 0);
        g_signal_connect_data(adapter, "notify::language",
                              (GCallback)gr_spell_lang_notify, NULL, NULL, 0);
        g_signal_connect_data(adapter, "notify::enabled",
                              (GCallback)gr_spell_enabled_notify, NULL, NULL, 0);
    }
    g_log_set_always_fatal(saved_fatal);
    if (!adapter) return 0u;
    g_object_set_data((gpointer)adapter, "gr-ctx", g_object_get_data((gpointer)tb, "gr-ctx"));
    g_object_set_data_full((gpointer)tb, "gr-spell-adapter", adapter, gr_spell_adapter_destroy);
    return (uint64_t)(uintptr_t)adapter;
}

/* Menu-driven language/enabled changes (the built-in libspelling context
   menu activates the adapter's own GActionGroup) are forwarded to Blood so
   the headerbar toggle and per-file metadata stay in sync. */
static void gr_spell_lang_notify(gpointer obj, GParamSpec *ps, gpointer ud) {
    (void)ps; (void)ud;
    if (gr_spell_guard) return;
    const char *lang = gr_spell_api.adapter_get_language
        ? gr_spell_api.adapter_get_language(obj) : NULL;
    gr_emit_ctx(gr_ctx_of_object(obj), GR_EV_VALUE_CHANGED, GR_SLOT_SPELL_LANG, 0, 0,
                lang ? lang : "");
}

static void gr_spell_enabled_notify(gpointer obj, GParamSpec *ps, gpointer ud) {
    (void)ps; (void)ud;
    if (gr_spell_guard) return;
    int on = gr_spell_api.adapter_get_enabled ? gr_spell_api.adapter_get_enabled(obj) : 1;
    gr_emit_ctx(gr_ctx_of_object(obj), GR_EV_TOGGLED, GR_SLOT_ACTION, on ? 1 : 0, 0,
                "toggle_spell");
}

/* ---- Reference-style spelling context menu (editor/menu.rs) -------------
   The libspelling adapter draws the underlines; the menu itself is built here
   so suggestions work even where the adapter's own corrections GMenuModel is
   not populated by synthetic/headless input. Actions mutate the buffer/checker
   directly; the resulting "changed"/notify signals flow back to Blood. */

static GtkWidget *gr_ctx_view = NULL;
static GMenu *gr_ctx_root = NULL;
static int gr_ctx_start = 0;
static int gr_ctx_end = 0;
static char gr_ctx_word[256] = "";

static void gr_ctx_suggest_cb(GSimpleAction *action, GVariant *param, gpointer ud) {
    (void)action; (void)ud;
    if (!gr_ctx_view || !param) return;
    const char *word = g_variant_get_string(param, NULL);
    GtkTextBuffer *b = gtk_text_view_get_buffer((GtkTextView *)gr_ctx_view);
    if (!b || !word || !word[0]) return;
    GtkTextIter s, e;
    gtk_text_buffer_get_iter_at_offset(b, &s, gr_ctx_start);
    gtk_text_buffer_get_iter_at_offset(b, &e, gr_ctx_end);
    gtk_text_buffer_begin_user_action(b);
    gtk_text_buffer_delete(b, &s, &e);
    GtkTextIter at;
    gtk_text_buffer_get_iter_at_offset(b, &at, gr_ctx_start);
    gtk_text_buffer_insert(b, &at, word, -1);
    gtk_text_buffer_end_user_action(b);
}

static void gr_ctx_refresh_corrections(GtkWidget *view) {
    if (!view) return;
    GtkTextBuffer *b = gtk_text_view_get_buffer((GtkTextView *)view);
    void *adapter = b ? g_object_get_data((gpointer)b, "gr-spell-adapter") : NULL;
    if (adapter && gr_spell_api.adapter_update_corrections) {
        gr_spell_api.adapter_update_corrections(adapter);
    }
    gtk_widget_queue_draw(view);
}

static void gr_ctx_add_cb(GSimpleAction *action, GVariant *param, gpointer ud) {
    (void)action; (void)param; (void)ud;
    if (gr_ctx_word[0] && gr_spell_checker && gr_spell_api.checker_add_word) {
        /* libspelling forwards this to enchant_dict_add, which persists to the
           user's personal dictionary ($XDG_CONFIG_HOME/enchant/<lang>.dic). */
        gr_spell_api.checker_add_word(gr_spell_checker, gr_ctx_word);
        gr_ctx_refresh_corrections(gr_ctx_view);
    }
}

static void gr_ctx_ignore_cb(GSimpleAction *action, GVariant *param, gpointer ud) {
    (void)action; (void)param; (void)ud;
    if (gr_ctx_word[0] && gr_spell_checker && gr_spell_api.checker_ignore_word) {
        /* Session-only ignore (enchant_dict_add_to_session), per platform
           spell-checker convention; nothing is written to disk. */
        gr_spell_api.checker_ignore_word(gr_spell_checker, gr_ctx_word);
        gr_ctx_refresh_corrections(gr_ctx_view);
    }
}

static void gr_ctx_peek_cb(GSimpleAction *action, GVariant *param, gpointer ud) {
    (void)action; (void)param; (void)ud;
    gr_emit_ctx(gr_ctx_view ? gr_ctx_of_widget((GtkWidget *)gr_ctx_view) : 0u,
                GR_EV_CLICKED, GR_SLOT_ACTION, 0, 0, "peek");
}

static void gr_ctx_spell_cb(GSimpleAction *action, GVariant *param, gpointer ud) {
    (void)action; (void)param; (void)ud;
    if (!gr_ctx_view) return;
    GtkTextBuffer *b = gtk_text_view_get_buffer((GtkTextView *)gr_ctx_view);
    void *adapter = b ? g_object_get_data((gpointer)b, "gr-spell-adapter") : NULL;
    if (!adapter || !gr_spell_api.adapter_set_enabled) return;
    int on = gr_spell_api.adapter_get_enabled ? gr_spell_api.adapter_get_enabled(adapter) : 1;
    /* No guard: the notify::enabled callback forwards the change to Blood. */
    gr_spell_api.adapter_set_enabled(adapter, on ? 0 : 1);
}

static void gr_ctx_language_cb(GSimpleAction *action, GVariant *param, gpointer ud) {
    (void)action; (void)ud;
    if (!gr_ctx_view) return;
    GtkTextBuffer *b = gtk_text_view_get_buffer((GtkTextView *)gr_ctx_view);
    void *adapter = b ? g_object_get_data((gpointer)b, "gr-spell-adapter") : NULL;
    if (!adapter || !gr_spell_api.adapter_set_language) return;
    const char *code = param ? g_variant_get_string(param, NULL) : "";
    /* No guard: notify::language persists the choice to file metadata. */
    gr_spell_api.adapter_set_language(adapter, (code && code[0]) ? code : gr_spell_default_lang);
}

static void gr_ctx_noop_cb(GSimpleAction *action, GVariant *param, gpointer ud) {
    (void)action; (void)param; (void)ud;
}

/* GMenu labels interpret '_' as a mnemonic; double it so language codes such
   as en_US render literally. Caller frees the returned string. */
static char *gr_menu_escape(const char *s) {
    size_t extra = 0;
    for (const char *p = s; *p; p++) if (*p == '_') extra++;
    size_t n = strlen(s) + extra;
    char *out = (char *)malloc(n + 1u);
    if (!out) return NULL;
    size_t j = 0;
    for (const char *p = s; *p; p++) {
        if (*p == '_') out[j++] = '_';
        out[j++] = *p;
    }
    out[j] = 0;
    return out;
}

static void gr_ctx_add_string_item(GMenu *menu, const char *label,
                                   const char *action, const char *target) {
    char *escaped = gr_menu_escape(label ? label : "");
    GMenuItem *item = g_menu_item_new(escaped ? escaped : label, NULL);
    free(escaped);
    /* The setter sinks the floating GVariant reference. */
    g_menu_item_set_action_and_target_value(item, action,
                                            g_variant_new_string(target ? target : ""));
    g_menu_append_item(menu, item);
    g_object_unref(item);
}

/* Rebuild the extra menu for the word at `iter` (called on every right press,
   before GTK opens the default context menu). */
static void gr_ctx_rebuild(GtkWidget *view, GtkTextIter *iter) {
    if (!gr_ctx_root) return;
    GtkTextBuffer *b = gtk_text_view_get_buffer((GtkTextView *)view);
    void *adapter = b ? g_object_get_data((gpointer)b, "gr-spell-adapter") : NULL;

    gr_ctx_word[0] = 0;
    gr_ctx_start = 0;
    gr_ctx_end = 0;
    gboolean misspelled = 0;
    GtkTextTag *tag = (adapter && gr_spell_api.adapter_get_tag)
        ? (GtkTextTag *)gr_spell_api.adapter_get_tag(adapter) : NULL;
    gboolean on_tag = (adapter && tag && iter) ? gtk_text_iter_has_tag(iter, tag) : 0;
    if (adapter && on_tag) {
        /* Exact misspelled-tag range (the reference behavior). */
        GtkTextIter s = *iter;
        GtkTextIter e = *iter;
        if (!gtk_text_iter_starts_tag(&s, tag))
            gtk_text_iter_backward_to_tag_toggle(&s, tag);
        if (!gtk_text_iter_ends_tag(&e, tag))
            gtk_text_iter_forward_to_tag_toggle(&e, tag);
        gr_ctx_start = gtk_text_iter_get_offset(&s);
        gr_ctx_end = gtk_text_iter_get_offset(&e);
        char *w = gtk_text_iter_get_text(&s, &e);
        if (w) {
            strncpy(gr_ctx_word, w, sizeof(gr_ctx_word) - 1u);
            gr_ctx_word[sizeof(gr_ctx_word) - 1u] = 0;
            g_free(w);
        }
        misspelled = 1;
    } else if (adapter && iter) {
        /* Fallback: the adapter tag instance is not always the one applied to
           the iter (observed with runtime-loaded libspelling). Expand to the
           GTK word under the pointer and ask the checker directly. */
        GtkTextIter s = *iter;
        GtkTextIter e = *iter;
        if (!gtk_text_iter_starts_word(&s)) gtk_text_iter_backward_word_start(&s);
        if (!gtk_text_iter_ends_word(&e)) gtk_text_iter_forward_word_end(&e);
        int so = gtk_text_iter_get_offset(&s);
        int eo = gtk_text_iter_get_offset(&e);
        if (eo > so) {
            char *w = gtk_text_iter_get_text(&s, &e);
            if (w && w[0]) {
                strncpy(gr_ctx_word, w, sizeof(gr_ctx_word) - 1u);
                gr_ctx_word[sizeof(gr_ctx_word) - 1u] = 0;
                gr_ctx_start = so;
                gr_ctx_end = eo;
                if (gr_spell_checker && gr_spell_api.checker_check_word) {
                    /* word_len -1 means NUL-terminated. */
                    misspelled = gr_spell_api.checker_check_word(gr_spell_checker, gr_ctx_word, -1L) ? 0 : 1;
                } else {
                    misspelled = 1;
                }
            }
            if (w) g_free(w);
        }
    }
    (void)on_tag;

    g_menu_remove_all(gr_ctx_root);

    /* Section 1: spelling suggestions (up to six, like the reference). */
    GMenu *suggestions = g_menu_new();
    if (misspelled) {
        int count = 0;
        char **corrections = (gr_spell_checker && gr_spell_api.checker_list_corrections)
            ? gr_spell_api.checker_list_corrections(gr_spell_checker, gr_ctx_word) : NULL;
        if (corrections) {
            for (int i = 0; corrections[i] && count < 6; i++) {
                gr_ctx_add_string_item(suggestions, corrections[i],
                                       "grctx.suggest", corrections[i]);
                count++;
            }
            g_strfreev(corrections);
        }
        if (count == 0) {
            GMenuItem *none = g_menu_item_new("No Suggestions", NULL);
            g_menu_item_set_attribute_value(none, "enabled", g_variant_new_boolean(0));
            g_menu_append_item(suggestions, none);
            g_object_unref(none);
        }
    }
    g_menu_append_section(gr_ctx_root, NULL, (GMenuModel *)suggestions);
    g_object_unref(suggestions);

    /* Section 2: dictionary actions, toggle and language submenu. */
    GMenu *actions = g_menu_new();
    if (adapter) {
        if (misspelled) {
            g_menu_append(actions, "Add to Dictionary", "grctx.add");
            g_menu_append(actions, "Ignore Word", "grctx.ignore");
        }
        GMenu *languages = g_menu_new();
        const char *current = (adapter && gr_spell_api.adapter_get_language)
            ? gr_spell_api.adapter_get_language(adapter) : NULL;
        if (!current || !current[0]) current = gr_spell_default_lang;
        /* System Default resets to the auto-selected locale code; the concrete
           active code gets the check in the list below. */
        gr_ctx_add_string_item(languages, "System Default", "grctx.language", "");
        void *provider = gr_spell_api.provider_get_default
            ? gr_spell_api.provider_get_default() : NULL;
        void *lang_model = (provider && gr_spell_api.provider_list_languages)
            ? gr_spell_api.provider_list_languages(provider) : NULL;
        if (lang_model) {
            unsigned int n = g_list_model_get_n_items(lang_model);
            for (unsigned int i = 0; i < n; i++) {
                void *lang = g_list_model_get_item(lang_model, i);
                const char *code = (lang && gr_spell_api.language_get_code)
                    ? gr_spell_api.language_get_code(lang) : NULL;
                if (code && code[0]) {
                    char label[160];
                    snprintf(label, sizeof(label), "%s %s",
                             strcmp(code, current) == 0 ? "✓" : " ", code);
                    gr_ctx_add_string_item(languages, label, "grctx.language", code);
                }
                if (lang) g_object_unref(lang);
            }
            g_object_unref(lang_model);
        }
        g_menu_append_submenu(actions, "Spelling Language", (GMenuModel *)languages);
        g_object_unref(languages);
        int enabled = (adapter && gr_spell_api.adapter_get_enabled)
            ? gr_spell_api.adapter_get_enabled(adapter) : 1;
        g_menu_append(actions, enabled ? "✓ Check Spelling" : "Check Spelling", "grctx.spell");
    }
    g_menu_append_section(gr_ctx_root, NULL, (GMenuModel *)actions);
    g_object_unref(actions);

    /* Section 3: Peek at the construct under the cursor. */
    GMenu *peek_menu = g_menu_new();
    g_menu_append(peek_menu, "Peek", "grctx.peek");
    g_menu_append_section(gr_ctx_root, NULL, (GMenuModel *)peek_menu);
    g_object_unref(peek_menu);
}

/* Right-click positions the insert mark at the pointer word (so Add/Ignore
   and the adapter act on it) and rebuilds the suggestion/language menu. */
static void gr_spell_right_click_cb(gpointer gesture, int n_press, double x, double y,
                                    gpointer user_data) {
    (void)gesture; (void)n_press;
    GtkWidget *view = (GtkWidget *)user_data;
    if (!view) return;
    GtkTextBuffer *b = gtk_text_view_get_buffer((GtkTextView *)view);
    if (!b) return;
    gr_ctx_view = view;
    gr_ctx_root = (GMenu *)g_object_get_data((gpointer)view, "gr-ctx-menu");
    GtkTextIter at;
    int bx = 0, by = 0;
    gtk_text_view_window_to_buffer_coords((GtkTextView *)view, 1 /* WIDGET */,
                                          (int)x, (int)y, &bx, &by);
    if (!gtk_text_view_get_iter_at_location((GtkTextView *)view, &at, bx, by)) {
        gtk_text_buffer_get_iter_at_mark(b, &at, gtk_text_buffer_get_insert(b));
    }
    GtkTextIter ss, ee;
    gboolean has_sel = gtk_text_buffer_get_selection_bounds(b, &ss, &ee);
    if (!has_sel) gtk_text_buffer_place_cursor(b, &at);
    gr_ctx_rebuild(view, &at);
}

static void gr_peek_ctrl_click_cb(gpointer gesture, int n_press, double x, double y,
                                  gpointer user_data) {
    (void)n_press;
    GtkWidget *view = (GtkWidget *)user_data;
    if (!view) return;
    unsigned int state = gtk_event_controller_get_current_event_state(
        (GtkEventController *)gesture);
    /* GDK_CONTROL_MASK = 1 << 2 */
    if ((state & 4u) == 0u) return;
    GtkTextBuffer *b = gtk_text_view_get_buffer((GtkTextView *)view);
    if (!b) return;
    GtkTextIter ss, ee;
    if (gtk_text_buffer_get_selection_bounds(b, &ss, &ee)) return;
    GtkTextIter at;
    int bx = 0, by = 0;
    gtk_text_view_window_to_buffer_coords((GtkTextView *)view, 1 /* WIDGET */,
                                          (int)x, (int)y, &bx, &by);
    if (!gtk_text_view_get_iter_at_location((GtkTextView *)view, &at, bx, by)) {
        gtk_text_buffer_get_iter_at_mark(b, &at, gtk_text_buffer_get_insert(b));
    }
    gtk_text_buffer_place_cursor(b, &at);
    gtk_gesture_set_state((void *)gesture, 1 /* CLAIMED */);
    gr_emit_ctx(gr_ctx_of_widget(view), GR_EV_CLICKED, GR_SLOT_ACTION, 0, 0, "peek");
}

/* Install the grctx action group, the dynamic extra menu and the right-click
   gesture. GTK supplies the standard Cut/Copy/Paste/Select-All items itself.
   Installed even without libspelling so Peek and Ctrl+click always work. */
static void gr_spell_install_view(GtkWidget *view, GtkTextBuffer *buffer) {
    if (!view || !buffer) return;
    gr_spell_init();

    gr_ctx_view = view;
    GSimpleActionGroup *group = g_simple_action_group_new();
    /* Per-view context menu model so multiple windows do not share one
       GMenu that a later window's right-click would rebuild. */
    GMenu *view_menu = g_menu_new();
    g_object_set_data((gpointer)view, "gr-ctx-menu", view_menu);
    struct { const char *name; const void *type; GCallback cb; } defs[] = {
        { "suggest", (const void *)"s", (GCallback)gr_ctx_suggest_cb },
        { "language", (const void *)"s", (GCallback)gr_ctx_language_cb },
        { "add", NULL, (GCallback)gr_ctx_add_cb },
        { "ignore", NULL, (GCallback)gr_ctx_ignore_cb },
        { "spell", NULL, (GCallback)gr_ctx_spell_cb },
        { "peek", NULL, (GCallback)gr_ctx_peek_cb },
        { "noop", NULL, (GCallback)gr_ctx_noop_cb },
    };
    for (size_t i = 0; i < sizeof(defs) / sizeof(defs[0]); i++) {
        GSimpleAction *act = g_simple_action_new(defs[i].name, defs[i].type);
        g_signal_connect_data(act, "activate", defs[i].cb, NULL, NULL, 0);
        g_action_map_add_action(group, act);
        g_object_unref(act);
    }
    gtk_widget_insert_action_group(view, "grctx", (gpointer)group);
    g_object_unref(group);

    gr_ctx_root = view_menu;
    gtk_text_view_set_extra_menu((GtkTextView *)view, (GMenuModel *)gr_ctx_root);
    /* Populate an initial menu for the current cursor position. */
    GtkTextIter cur;
    gtk_text_buffer_get_iter_at_mark(buffer, &cur, gtk_text_buffer_get_insert(buffer));
    gr_ctx_rebuild(view, &cur);

    GtkEventController *click = gtk_gesture_click_new();
    if (click) {
        gtk_gesture_single_set_button(click, 3 /* GDK_BUTTON_SECONDARY */);
        gtk_event_controller_set_propagation_phase(click, 1 /* CAPTURE */);
        g_signal_connect_data(click, "pressed", (GCallback)gr_spell_right_click_cb,
                              view, NULL, 0);
        gtk_widget_add_controller(view, click);
    }
    GtkEventController *peek_click = gtk_gesture_click_new();
    if (peek_click) {
        gtk_gesture_single_set_button(peek_click, 1 /* GDK_BUTTON_PRIMARY */);
        gtk_event_controller_set_propagation_phase(peek_click, 1 /* CAPTURE */);
        g_signal_connect_data(peek_click, "pressed", (GCallback)gr_peek_ctrl_click_cb,
                              view, NULL, 0);
        gtk_widget_add_controller(view, peek_click);
    }
}

void gr_spellcheck_set_enabled(uint64_t buf, int32_t enabled) {
    if (!buf || !gr_spell_init()) return;
    void *adapter = g_object_get_data((gpointer)(uintptr_t)buf, "gr-spell-adapter");
    if (!adapter) return;
    gr_spell_guard = 1;
    gr_spell_api.adapter_set_enabled(adapter, enabled != 0);
    gr_spell_guard = 0;
}

void gr_spellcheck_set_language(uint64_t buf, const uint8_t *p, size_t n) {
    if (!buf || !gr_spell_init()) return;
    void *adapter = g_object_get_data((gpointer)(uintptr_t)buf, "gr-spell-adapter");
    if (!adapter || !gr_spell_api.adapter_set_language) return;
    char *lang = gr_str(p, n);
    const char *chosen = (lang && lang[0]) ? lang : gr_spell_default_lang;
    gr_spell_guard = 1;
    gr_spell_api.adapter_set_language(adapter, chosen);
    gr_spell_guard = 0;
    free(lang);
}

size_t gr_spellcheck_language(uint64_t buf, uint8_t *out, size_t cap) {
    if (out && cap > 0u) out[0] = 0u;
    if (!buf || !gr_spell_init()) return 0u;
    void *adapter = g_object_get_data((gpointer)(uintptr_t)buf, "gr-spell-adapter");
    if (!adapter || !gr_spell_api.adapter_get_language) return 0u;
    return gr_copy_out(gr_spell_api.adapter_get_language(adapter), out, cap);
}

/* Per-file spell language (`05-file-formats...md` §4). The reference stores a
   GVFS `metadata::` attribute; this build also writes a `user.` xattr through
   GIO's `xattr::` namespace so the choice persists on systems without the
   gvfs metadata daemon (tmpfs/CI). Reads prefer GVFS metadata, then xattr. */
size_t gr_file_spell_language(const uint8_t *path, size_t pn, uint8_t *out, size_t cap) {
    if (out && cap > 0u) out[0] = 0u;
    if (!path || pn == 0u) return 0u;
    char *p = gr_str(path, pn);
    GFile *f = g_file_new_for_path(p);
    free(p);
    if (!f) return 0u;
    GError *err = NULL;
    GFileInfo *info = g_file_query_info(
        f, "metadata::griffel-spell-language,xattr::griffel-spell-language",
        0 /* NONE */, NULL, &err);
    if (err) g_error_free(err);
    size_t n = 0u;
    if (info) {
        const char *v = g_file_info_get_attribute_string(info, "metadata::griffel-spell-language");
        if (!v || !v[0]) v = g_file_info_get_attribute_string(info, "xattr::griffel-spell-language");
        if (v && v[0]) n = gr_copy_out(v, out, cap);
        g_object_unref(info);
    }
    g_object_unref(f);
    return n;
}

int32_t gr_file_set_spell_language(const uint8_t *path, size_t pn,
                                    const uint8_t *lang, size_t ln) {
    if (!path || pn == 0u) return 0;
    char *p = gr_str(path, pn);
    char *v = gr_str(lang, ln);
    GFile *f = g_file_new_for_path(p);
    free(p);
    if (!f) { free(v); return 0; }
    int32_t any = 0;
    GError *err = NULL;
    if (g_file_set_attribute_string(f, "metadata::griffel-spell-language",
                                    v ? v : "", 0, NULL, &err)) any = 1;
    if (err) { g_error_free(err); err = NULL; }
    if (g_file_set_attribute_string(f, "xattr::griffel-spell-language",
                                    v ? v : "", 0, NULL, &err)) any = 1;
    if (err) g_error_free(err);
    g_object_unref(f);
    free(v);
    return any;
}

/* Sortable unique snapshot id: UTC timestamp prefix (oldest-first ordering)
   plus a short random suffix. */
size_t gr_snapshot_id(uint8_t *out, size_t cap) {
    if (out && cap > 0u) out[0] = 0u;
    GDateTime *now = g_date_time_new_now_utc();
    char stamp[48];
    stamp[0] = 0;
    if (now) {
        gchar *s = g_date_time_format(now, "snap-%Y%m%d-%H%M%S");
        if (s) {
            strncpy(stamp, s, sizeof(stamp) - 1u);
            stamp[sizeof(stamp) - 1u] = 0;
            g_free(s);
        }
        g_date_time_unref(now);
    }
    if (!stamp[0]) strcpy(stamp, "snap");
    gchar *uuid = g_uuid_string_random();
    char combined[96];
    if (uuid && uuid[0]) {
        /* First 8 hex chars of the uuid are enough to disambiguate same-second crashes. */
        char shortu[16];
        size_t ul = strlen(uuid);
        size_t take = ul < 8u ? ul : 8u;
        memcpy(shortu, uuid, take);
        shortu[take] = 0;
        snprintf(combined, sizeof(combined), "%s-%s", stamp, shortu);
    } else {
        snprintf(combined, sizeof(combined), "%s-x", stamp);
    }
    if (uuid) g_free(uuid);
    return gr_copy_out(combined, out, cap);
}

/* ---------------- File change monitor (external edits, per window) -------- */

#define GR_MAX_WATCHES 32u
typedef struct {
    uint64_t ctx;
    GFileMonitor *monitor;
    unsigned int coalesce;
} GrWatch;
static GrWatch gr_watches[GR_MAX_WATCHES];

static GrWatch *gr_watch_find(uint64_t ctx) {
    for (unsigned int i = 0; i < GR_MAX_WATCHES; i++) {
        if (gr_watches[i].ctx == ctx) return &gr_watches[i];
    }
    return NULL;
}

static GrWatch *gr_watch_alloc(uint64_t ctx) {
    GrWatch *w = gr_watch_find(ctx);
    if (w) return w;
    for (unsigned int i = 0; i < GR_MAX_WATCHES; i++) {
        if (gr_watches[i].ctx == 0u && gr_watches[i].monitor == NULL &&
            gr_watches[i].coalesce == 0u) {
            gr_watches[i].ctx = ctx;
            return &gr_watches[i];
        }
    }
    return NULL;
}

static gboolean gr_file_monitor_fire(gpointer data) {
    uint64_t ctx = (uint64_t)(uintptr_t)data;
    GrWatch *w = gr_watch_find(ctx);
    if (w) w->coalesce = 0u;
    gr_emit_ctx(ctx, GR_EV_CLICKED, GR_SLOT_ACTION, 0, 0, "file_changed_external");
    return 0; /* G_SOURCE_REMOVE */
}

static void gr_file_monitor_changed(GFileMonitor *mon, GFile *file, GFile *other,
                                    int event_type, gpointer data) {
    (void)mon; (void)file; (void)other;
    uint64_t ctx = (uint64_t)(uintptr_t)data;
    /* Metadata/xattr writes (including our own language persistence) must not
       raise the "file changed on disk" banner. */
    if (event_type == GR_FM_ATTRIBUTE_CHANGED) return;
    if (event_type != GR_FM_CHANGED && event_type != GR_FM_CHANGES_DONE &&
        event_type != GR_FM_DELETED && event_type != GR_FM_CREATED &&
        event_type != GR_FM_MOVED && event_type != GR_FM_RENAMED) return;
    GrWatch *w = gr_watch_find(ctx);
    if (!w) return;
    /* Coalesce a burst of CHANGED signals from one external write. */
    if (w->coalesce == 0u) {
        w->coalesce = g_timeout_add(250u, gr_file_monitor_fire, (gpointer)(uintptr_t)ctx);
    }
}

void gr_file_unwatch(uint64_t ctx);

void gr_file_watch(uint64_t ctx, const uint8_t *path, size_t n) {
    if (ctx == 0u) return;
    gr_file_unwatch(ctx);
    if (!path || n == 0u) return;
    char *p = gr_str(path, n);
    GFile *f = g_file_new_for_path(p);
    free(p);
    if (!f) return;
    GError *err = NULL;
    GFileMonitor *m = g_file_monitor_file(f, GR_FILE_MONITOR_WATCH_MOVES, NULL, &err);
    if (err) g_error_free(err);
    if (m) {
        GrWatch *w = gr_watch_alloc(ctx);
        if (w) {
            g_signal_connect_data(m, "changed", (GCallback)gr_file_monitor_changed,
                                  (gpointer)(uintptr_t)ctx, NULL, 0);
            w->monitor = m; /* keep the monitor alive until unwatch */
        } else {
            g_object_unref(m);
        }
    }
    g_object_unref(f);
}

void gr_file_unwatch(uint64_t ctx) {
    GrWatch *w = gr_watch_find(ctx);
    if (!w) return;
    if (w->coalesce != 0u) {
        g_source_remove(w->coalesce);
        w->coalesce = 0u;
    }
    if (w->monitor) {
        g_file_monitor_cancel(w->monitor);
        g_object_unref(w->monitor);
        w->monitor = NULL;
    }
    w->ctx = 0u;
}

/* ---------------- GSettings, clipboard, file dialogs, open URI ---------------- */

uint64_t gr_settings_new(const uint8_t *p, size_t n) {
    char *s = gr_str(p, n);
    GSettings *gs = s ? g_settings_new(s) : NULL;
    free(s);
    return (uint64_t)(uintptr_t)gs;
}
void gr_settings_unref(uint64_t gs) {
    if (gs) g_object_unref((gpointer)(uintptr_t)gs);
}
int32_t gr_settings_bool(uint64_t gs, const uint8_t *p, size_t n) {
    if (!gs) return 0;
    char *k = gr_str(p, n);
    int32_t v = k ? (g_settings_get_boolean((GSettings *)(uintptr_t)gs, k) ? 1 : 0) : 0;
    free(k);
    return v;
}
int32_t gr_settings_set_bool(uint64_t gs, const uint8_t *p, size_t n, int32_t v) {
    if (!gs) return 0;
    char *k = gr_str(p, n);
    int32_t ok = k ? (g_settings_set_boolean((GSettings *)(uintptr_t)gs, k, v != 0) ? 1 : 0) : 0;
    free(k);
    return ok;
}
int32_t gr_settings_int(uint64_t gs, const uint8_t *p, size_t n) {
    if (!gs) return 0;
    char *k = gr_str(p, n);
    int32_t v = k ? g_settings_get_int((GSettings *)(uintptr_t)gs, k) : 0;
    free(k);
    return v;
}
int32_t gr_settings_set_int(uint64_t gs, const uint8_t *p, size_t n, int32_t v) {
    if (!gs) return 0;
    char *k = gr_str(p, n);
    int32_t ok = k ? (g_settings_set_int((GSettings *)(uintptr_t)gs, k, v) ? 1 : 0) : 0;
    free(k);
    return ok;
}
size_t gr_settings_string(uint64_t gs, const uint8_t *p, size_t n, uint8_t *out, size_t cap) {
    if (!gs) return 0u;
    char *k = gr_str(p, n);
    char *v = k ? g_settings_get_string((GSettings *)(uintptr_t)gs, k) : NULL;
    size_t r = gr_copy_out(v, out, cap);
    if (v) g_free(v);
    free(k);
    return r;
}
int32_t gr_settings_set_string(uint64_t gs, const uint8_t *p, size_t n,
                               const uint8_t *v, size_t vn) {
    if (!gs) return 0;
    char *k = gr_str(p, n);
    char *s = gr_str(v, vn);
    int32_t ok = (k && s) ? (g_settings_set_string((GSettings *)(uintptr_t)gs, k, s) ? 1 : 0) : 0;
    free(k);
    free(s);
    return ok;
}

int32_t gr_clipboard_set(const uint8_t *p, size_t n) {
    gpointer display = gdk_display_get_default();
    if (!display) return 0;
    char *s = gr_str(p, n);
    if (!s) return 0;
    gdk_clipboard_set_text(gdk_display_get_clipboard(display), s);
    free(s);
    return 1;
}
void gr_clipboard_request(void) {
    gpointer display = gdk_display_get_default();
    if (display) gdk_clipboard_read_text_async(gdk_display_get_clipboard(display), NULL,
                                                (GAsyncReadyCallback)gr_clipboard_read_cb, NULL);
}
int32_t gr_open_uri(const uint8_t *p, size_t n) {
    char *s = gr_str(p, n);
    GError *err = NULL;
    int32_t ok = s ? (g_app_info_launch_default_for_uri(s, NULL, &err) ? 1 : 0) : 0;
    if (err) g_error_free(err);
    free(s);
    return ok;
}

void gr_file_dialog(uint64_t win, int32_t mode, const uint8_t *title, size_t tn,
                    const uint8_t *initial, size_t in, const uint8_t *folder, size_t fn,
                    uint32_t slot) {
    GtkFileDialog *dlg = gtk_file_dialog_new();
    if (win) {
        uint64_t ctx = gr_ctx_of_widget((GtkWidget *)(uintptr_t)win);
        if (ctx) g_object_set_data((gpointer)dlg, "gr-ctx", (gpointer)(uintptr_t)ctx);
    }
    char *t = gr_str(title, tn);
    char *p = gr_str(initial, in);
    char *f = gr_str(folder, fn);
    if (t) gtk_file_dialog_set_title(dlg, t);
    if (p && p[0]) {
        if (mode == 0 || mode == 2) gtk_file_dialog_set_initial_file(dlg, g_file_new_for_path(p));
        else gtk_file_dialog_set_initial_name(dlg, p);
    }
    if (f && f[0]) gtk_file_dialog_set_initial_folder(dlg, g_file_new_for_path(f));
    free(t);
    free(p);
    free(f);
    if (mode == 0 || mode == 2) {
        gtk_file_dialog_open(dlg, win ? (GtkWindow *)(uintptr_t)win : NULL, NULL,
                             (GAsyncReadyCallback)gr_file_cb, (gpointer)(uintptr_t)slot);
    } else {
        gtk_file_dialog_save(dlg, win ? (GtkWindow *)(uintptr_t)win : NULL, NULL,
                             (GAsyncReadyCallback)gr_file_cb, (gpointer)(uintptr_t)slot);
    }
}

uint64_t gr_monotonic_ms(void) {
    return (uint64_t)(g_get_monotonic_time() / 1000);
}

/* ===========================================================================
 * UI parity additions: managed CSS, palette tags, adaptive metrics, scroll
 * sync, context-menu trimming, transitions, drag-and-drop, recents, the
 * About window and the shortcuts window. All signals keep flowing through
 * the same pull-mode event queue (gr_emit).
 * =========================================================================== */

/* ---- Extra externs (headerless shim: declare only what is used) --------- */

typedef struct _GtkAdjustment GtkAdjustment;
typedef struct _GtkScrolledWindow GtkScrolledWindow;
typedef struct _GtkStack GtkStack;
typedef struct _GtkRevealer GtkRevealer;
typedef struct _GtkRecentManager GtkRecentManager;
typedef struct _GtkBuilder GtkBuilder;
typedef struct _GObject GObject;

typedef struct _PangoContext PangoContext;
typedef struct _PangoFontDescription PangoFontDescription;
typedef struct _PangoFontMetrics PangoFontMetrics;
extern PangoContext *gtk_widget_get_pango_context(GtkWidget *widget);
extern PangoFontDescription *pango_font_description_from_string(const char *str);
extern void pango_font_description_set_absolute_size(PangoFontDescription *desc, double size);
extern PangoFontMetrics *pango_context_get_metrics(PangoContext *context,
                                                   const PangoFontDescription *desc,
                                                   gpointer language);
extern int pango_font_metrics_get_approximate_char_width(PangoFontMetrics *metrics);
extern void pango_font_metrics_unref(PangoFontMetrics *metrics);
extern void pango_font_description_free(PangoFontDescription *desc);

extern GtkAdjustment *gtk_scrolled_window_get_vadjustment(GtkScrolledWindow *sw);
extern double gtk_adjustment_get_upper(GtkAdjustment *a);
extern double gtk_adjustment_get_page_size(GtkAdjustment *a);
extern double gtk_adjustment_get_value(GtkAdjustment *a);
extern void gtk_adjustment_set_value(GtkAdjustment *a, double value);

extern gboolean gtk_text_view_get_iter_at_location(GtkTextView *view, GtkTextIter *iter,
                                                   int x, int y);

extern void gtk_stack_set_transition_type(GtkStack *stack, int transition);
extern void gtk_stack_set_transition_duration(GtkStack *stack, unsigned int duration);
extern void gtk_revealer_set_transition_type(GtkRevealer *revealer, int transition);
extern void gtk_revealer_set_transition_duration(GtkRevealer *revealer, unsigned int duration);

extern GtkWidget *gtk_event_controller_get_widget(GtkEventController *controller);
extern uint64_t gtk_drop_target_new(uint64_t type, int actions);
extern gpointer g_value_get_boxed(const gpointer value);
extern const char *g_value_get_string(const gpointer value);
extern uint64_t gdk_file_list_get_type(void);
typedef struct _GdkFileList GrGdkFileList;
typedef struct GrGSList { gpointer data; struct GrGSList *next; } GrGSList;
extern GrGSList *gdk_file_list_get_files(GrGdkFileList *list);

extern GtkRecentManager *gtk_recent_manager_get_default(void);
extern gboolean gtk_recent_manager_add_item(GtkRecentManager *manager, const char *uri);
extern gboolean gtk_recent_manager_remove_item(GtkRecentManager *manager, const char *uri);
typedef struct _GtkRecentInfo GtkRecentInfo;
typedef struct GrGList { gpointer data; struct GrGList *next; struct GrGList *prev; } GrGList;
extern GrGList *gtk_recent_manager_get_items(GtkRecentManager *manager);
extern const char *gtk_recent_info_get_uri(GtkRecentInfo *info);
extern gboolean gtk_recent_info_exists(GtkRecentInfo *info);
extern void gtk_recent_info_unref(GtkRecentInfo *info);
extern void g_list_free(GrGList *list);
extern char *g_file_get_uri(GFile *file);
extern GFile *g_file_new_for_uri(const char *uri);
extern char *g_strdup(const char *s);

typedef struct _GtkCssProvider GtkCssProvider;

extern const char *webkit_web_view_get_title(WebKitWebView *web_view);
extern void webkit_web_view_evaluate_javascript(WebKitWebView *web_view, const char *script,
                                                long length, const char *world,
                                                const char *source_uri, GCancellable *c,
                                                gpointer cb, gpointer user_data);
typedef struct _WebKitContextMenu GrWebKitContextMenu;
typedef struct _WebKitContextMenuItem GrWebKitContextMenuItem;
extern GrGList *webkit_context_menu_get_items(GrWebKitContextMenu *menu);
extern void webkit_context_menu_remove(GrWebKitContextMenu *menu, GrWebKitContextMenuItem *item);
extern int webkit_context_menu_item_get_stock_action(GrWebKitContextMenuItem *item);

extern GtkWidget *adw_about_window_new(void);
extern void adw_about_window_set_application_name(gpointer win, const char *name);
extern void adw_about_window_set_application_icon(gpointer win, const char *icon);
extern void adw_about_window_set_developer_name(gpointer win, const char *name);
extern void adw_about_window_set_version(gpointer win, const char *version);
extern void adw_about_window_set_comments(gpointer win, const char *comments);
extern void adw_about_window_set_website(gpointer win, const char *website);
extern void adw_about_window_set_issue_url(gpointer win, const char *url);
extern void adw_about_window_set_copyright(gpointer win, const char *copyright);
extern void adw_about_window_set_license_type(gpointer win, int license);
extern void adw_about_window_set_developers(gpointer win, const char **developers);
extern void adw_about_window_set_designers(gpointer win, const char **designers);
extern void adw_about_window_add_link(gpointer win, const char *title, const char *url);

extern GtkBuilder *gtk_builder_new_from_string(const char *string, long length);
extern GObject *gtk_builder_get_object(GtkBuilder *builder, const char *name);

/* ---- Managed application CSS (single replaceable provider) -------------- */

static GtkCssProvider *gr_app_css_provider = NULL;

void gr_css_set_app(const uint8_t *p, size_t n) {
    char *css = gr_str(p, n);
    gpointer display = gdk_display_get_default();
    if (display && css) {
        if (!gr_app_css_provider) {
            gr_app_css_provider = gtk_css_provider_new();
            gtk_style_context_add_provider_for_display(display, gr_app_css_provider, 600u);
        }
        gtk_css_provider_load_from_data(gr_app_css_provider, css, -1);
    }
    free(css);
}

/* ---- Palette-driven text tags ------------------------------------------- */

static void gr_tag_color(GtkTextBuffer *tb, const char *name,
                         const char *fg, const char *bg) {
    GtkTextTagTable *table = gtk_text_buffer_get_tag_table(tb);
    if (!table) return;
    GtkTextTag *tag = gtk_text_tag_table_lookup(table, name);
    if (!tag) return;
    if (fg) g_object_set((gpointer)tag, "foreground", fg, NULL);
    if (bg) g_object_set((gpointer)tag, "background", bg, NULL);
}

void gr_buffer_apply_palette(uint64_t buf,
                             const uint8_t *p_code_bg, size_t n_code_bg,
                             const uint8_t *p_code_fg, size_t n_code_fg,
                             const uint8_t *p_accent, size_t n_accent,
                             const uint8_t *p_dim, size_t n_dim,
                             const uint8_t *p_str, size_t n_str,
                             const uint8_t *p_num, size_t n_num,
                             const uint8_t *p_kw, size_t n_kw,
                             const uint8_t *p_search_bg, size_t n_search_bg,
                             const uint8_t *p_search_fg, size_t n_search_fg,
                             const uint8_t *p_dim_focus, size_t n_dim_focus) {
    if (!buf) return;
    char *code_bg = gr_str(p_code_bg, n_code_bg);
    char *code_fg = gr_str(p_code_fg, n_code_fg);
    char *accent = gr_str(p_accent, n_accent);
    char *dim = gr_str(p_dim, n_dim);
    char *strc = gr_str(p_str, n_str);
    char *numc = gr_str(p_num, n_num);
    char *kwc = gr_str(p_kw, n_kw);
    char *search_bg = gr_str(p_search_bg, n_search_bg);
    char *search_fg = gr_str(p_search_fg, n_search_fg);
    char *dim_focus = gr_str(p_dim_focus, n_dim_focus);
    GtkTextBuffer *tb = (GtkTextBuffer *)(uintptr_t)buf;
    gr_tag_color(tb, "md-code", code_fg, code_bg);
    gr_tag_color(tb, "md-fence", NULL, code_bg);
    gr_tag_color(tb, "md-link-label", accent, NULL);
    gr_tag_color(tb, "md-dim", dim, NULL);
    gr_tag_color(tb, "md-quote", dim, NULL);
    gr_tag_color(tb, "md-code-comment", dim, NULL);
    gr_tag_color(tb, "md-code-str", strc, NULL);
    gr_tag_color(tb, "md-code-num", numc, NULL);
    gr_tag_color(tb, "md-code-keyword", kwc, NULL);
    gr_tag_color(tb, "gr-search", search_fg, search_bg);
    gr_tag_color(tb, "gr-dim", dim_focus, NULL);
    free(code_bg); free(code_fg); free(accent); free(dim); free(strc);
    free(numc); free(kwc); free(search_bg); free(search_fg); free(dim_focus);
}

/* ---- Adaptive column metrics -------------------------------------------- */

double gr_view_char_width(uint64_t view, int32_t font_px) {
    if (!view) return (double)font_px * 0.6;
    GtkWidget *w = (GtkWidget *)(uintptr_t)view;
    PangoContext *ctx = gtk_widget_get_pango_context(w);
    if (!ctx) return (double)font_px * 0.6;
    PangoFontDescription *desc = pango_font_description_from_string("Monospace");
    if (!desc) return (double)font_px * 0.6;
    pango_font_description_set_absolute_size(desc, (double)font_px * 1024.0);
    PangoFontMetrics *metrics = pango_context_get_metrics(ctx, desc, NULL);
    double result = (double)font_px * 0.6;
    if (metrics) {
        int cw = pango_font_metrics_get_approximate_char_width(metrics);
        if (cw > 0) result = (double)cw / 1024.0;
        pango_font_metrics_unref(metrics);
    }
    pango_font_description_free(desc);
    return result;
}

void gr_view_set_hmargins(uint64_t view, int32_t left, int32_t right) {
    if (!view) return;
    GtkWidget *w = (GtkWidget *)(uintptr_t)view;
    gtk_text_view_set_left_margin(w, left);
    gtk_text_view_set_right_margin(w, right);
}

void gr_view_set_vmargins(uint64_t view, int32_t top, int32_t bottom) {
    if (!view) return;
    GtkWidget *w = (GtkWidget *)(uintptr_t)view;
    gtk_text_view_set_top_margin(w, top);
    gtk_text_view_set_bottom_margin(w, bottom);
}

/* ---- Editor scroll fraction --------------------------------------------- */

double gr_scrolled_get_vfraction(uint64_t sw) {
    if (!sw) return 0.0;
    GtkAdjustment *a = gtk_scrolled_window_get_vadjustment((GtkScrolledWindow *)(uintptr_t)sw);
    if (!a) return 0.0;
    double upper = gtk_adjustment_get_upper(a) - gtk_adjustment_get_page_size(a);
    if (upper <= 0.0) return 0.0;
    double f = gtk_adjustment_get_value(a) / upper;
    if (f < 0.0) f = 0.0;
    if (f > 1.0) f = 1.0;
    return f;
}

void gr_scrolled_set_vfraction(uint64_t sw, double fraction) {
    if (!sw) return;
    GtkAdjustment *a = gtk_scrolled_window_get_vadjustment((GtkScrolledWindow *)(uintptr_t)sw);
    if (!a) return;
    double upper = gtk_adjustment_get_upper(a) - gtk_adjustment_get_page_size(a);
    if (upper <= 0.0) return;
    if (fraction < 0.0) fraction = 0.0;
    if (fraction > 1.0) fraction = 1.0;
    gtk_adjustment_set_value(a, fraction * upper);
}

/* ---- Preview scroll sync (line-accurate via source position anchors) ----- */

static void gr_web_title_notify_cb(gpointer obj, gpointer pspec, gpointer data) {
    (void)pspec;
    WebKitWebView *wv = (WebKitWebView *)obj;
    const char *title = webkit_web_view_get_title(wv);
    if (title && strncmp(title, "grscroll:", 9) == 0) {
        gr_emit_ctx(gr_ctx_of_widget((GtkWidget *)wv), GR_EV_VALUE_CHANGED,
                    (uint32_t)(uintptr_t)data, 0, 0, title + 9);
    }
}

static const char *gr_preview_reporter =
    "(function(){"
    "function blocks(){return document.querySelectorAll('[data-sourcepos]');}"
    "function pos(el){var a=el.getAttribute('data-sourcepos')||'';"
    "var m=a.match(/^(\\d+):\\d+-(\\d+):\\d+$/);return m?[+m[1],+m[2]]:[1,1];}"
    "window.__grScrollToLine=function(line,total){"
    "var els=blocks();"
    "if(!els.length){var max=document.documentElement.scrollHeight-window.innerHeight;"
    "var f=total>1?Math.max(0,Math.min(1,(line-1)/(total-1))):0;"
    "window.scrollTo(0,f*max);return;}"
    "var maxL=1;for(var i=0;i<els.length;i++){var p=pos(els[i]);if(p[1]>maxL)maxL=p[1];}"
    "var target=Math.max(1,Math.min(maxL,line));"
    "var prev=null;"
    "for(var i=0;i<els.length;i++){var el=els[i];var p=pos(el);"
    "var top=el.getBoundingClientRect().top+window.scrollY;"
    "if(p[0]<=target)prev={el:el,s:p[0],e:p[1],top:top};}"
    "var y=0;if(prev){var h=prev.el.getBoundingClientRect().height;"
    "var span=Math.max(1,prev.e-prev.s);var frac=(target-prev.s)/span;"
    "y=prev.top+frac*h;}"
    "var max=document.documentElement.scrollHeight-window.innerHeight;"
    "y=Math.max(0,Math.min(max,y));window.scrollTo(0,y);};"
    "if(window.__grs)return;window.__grs=1;var last=0;"
    "function report(){var now=Date.now();if(now-last<70)return;last=now;"
    "var els=blocks();"
    "if(els.length){var maxL=1;var top=window.scrollY+1;var best=null;"
    "for(var i=0;i<els.length;i++){var el=els[i];var p=pos(el);"
    "if(p[1]>maxL)maxL=p[1];"
    "var t=el.getBoundingClientRect().top+window.scrollY;"
    "if(t<=top)best={el:el,s:p[0],e:p[1],t:t};}"
    "var line=1;if(best){var h=best.el.getBoundingClientRect().height;"
    "var span=Math.max(1,best.e-best.s);"
    "var f=h>0?(top-best.t)/h:0;f=Math.max(0,Math.min(1,f));"
    "line=Math.round(best.s+f*span);if(line<1)line=1;}"
    "document.title='grscroll:'+line+':'+maxL;}"
    "else{var total=parseInt(document.body.getAttribute('data-total-lines')||'0',10);"
    "var max=document.documentElement.scrollHeight-window.innerHeight;"
    "var f=max>0?Math.min(1,Math.max(0,window.scrollY/max)):0;"
    "if(total>1){var ln=Math.round(f*(total-1))+1;"
    "document.title='grscroll:'+ln+':'+total;}"
    "else{document.title='grscroll:'+f.toFixed(4);}}}"
    "window.addEventListener('scroll',report,{passive:true});"
    "})();";

/* Freeze frame snapshot into a bound GtkPicture (previous rendered frame). */
static void gr_snapshot_ready(gpointer source, gpointer result, gpointer data);
typedef struct { WebKitWebView *wv; GtkWidget *pic; } GrSnapCtx;

static void gr_snapshot_ready(gpointer source, gpointer result, gpointer data) {
    (void)source;
    GrSnapCtx *ctx = (GrSnapCtx *)data;
    if (!ctx) return;
    GError *err = NULL;
    gpointer texture = webkit_web_view_get_snapshot_finish(ctx->wv, result, &err);
    if (texture && ctx->pic) {
        gtk_picture_set_paintable(ctx->pic, texture);
        g_object_unref(texture);
    }
    if (err) g_error_free(err);
    if (ctx->wv) g_object_unref(ctx->wv);
    if (ctx->pic) g_object_unref(ctx->pic);
    free(ctx);
}

static void gr_web_request_snapshot(WebKitWebView *wv) {
    if (!wv) return;
    GtkWidget *pic = (GtkWidget *)g_object_get_data((gpointer)wv, "gr-freeze-pic");
    if (!pic) return;
    GrSnapCtx *ctx = (GrSnapCtx *)malloc(sizeof(GrSnapCtx));
    if (!ctx) return;
    ctx->wv = (WebKitWebView *)g_object_ref((gpointer)wv);
    ctx->pic = (GtkWidget *)g_object_ref((gpointer)pic);
    /* WEBKIT_SNAPSHOT_REGION_VISIBLE = 0, OPTIONS_NONE = 0 */
    webkit_web_view_get_snapshot(wv, 0, 0, NULL, (GAsyncReadyCallback)gr_snapshot_ready, ctx);
}

static void gr_web_load_changed_cb(gpointer obj, int event, gpointer data) {
    WebKitWebView *wv = (WebKitWebView *)obj;
    /* WEBKIT_LOAD_FINISHED == 3 */
    if (event != 3) return;
    const char *ls = (const char *)g_object_get_data((gpointer)wv, "gr-scroll-line");
    const char *frac = (const char *)g_object_get_data((gpointer)wv, "gr-scroll-frac");
    char js[2048];
    if (ls && ls[0]) {
        snprintf(js, sizeof(js),
                 "%s;window.__grScrollToLine(%s);true;", gr_preview_reporter, ls);
    } else if (frac && frac[0]) {
        snprintf(js, sizeof(js),
                 "%s;window.scrollTo(0,(%s)*(document.documentElement.scrollHeight-window.innerHeight));true;",
                 gr_preview_reporter, frac);
    } else {
        snprintf(js, sizeof(js), "%s;true;", gr_preview_reporter);
    }
    webkit_web_view_evaluate_javascript(wv, js, -1, NULL, NULL, NULL, NULL, NULL);
    gr_web_request_snapshot(wv);
}

void gr_preview_scroll_setup(uint64_t web, uint32_t slot) {
    if (!web) return;
    WebKitWebView *wv = (WebKitWebView *)(uintptr_t)web;
    g_signal_connect_data(wv, "notify::title", (GCallback)gr_web_title_notify_cb,
                          (gpointer)(uintptr_t)slot, NULL, 0);
    g_signal_connect_data(wv, "load-changed", (GCallback)gr_web_load_changed_cb,
                          (gpointer)(uintptr_t)slot, NULL, 0);
}

static void gr_web_load_finished_emit(gpointer obj, int event, gpointer data) {
    if (event != 3) return;
    gr_emit_ctx(gr_ctx_of_widget((GtkWidget *)obj), GR_EV_SIGNAL,
                (uint32_t)(uintptr_t)data, (int64_t)(uintptr_t)obj, 0, NULL);
}

void gr_web_connect_load_finished(uint64_t web, uint32_t slot) {
    if (!web) return;
    g_signal_connect_data((gpointer)(uintptr_t)web, "load-changed",
                          (GCallback)gr_web_load_finished_emit,
                          (gpointer)(uintptr_t)slot, NULL, 0);
}

void gr_web_bind_freeze(uint64_t web, uint64_t pic) {
    if (!web) return;
    g_object_set_data((gpointer)(uintptr_t)web, "gr-freeze-pic", (gpointer)(uintptr_t)pic);
}

void gr_web_store_scroll_fraction(uint64_t web, double fraction) {
    if (!web) return;
    if (fraction < 0.0) fraction = 0.0;
    if (fraction > 1.0) fraction = 1.0;
    char num[64];
    snprintf(num, sizeof(num), "%.4f", fraction);
    g_object_set_data_full((gpointer)(uintptr_t)web, "gr-scroll-frac",
                           g_strdup(num), g_free);
}

void gr_web_store_scroll_line(uint64_t web, int32_t line, int32_t total) {
    if (!web) return;
    if (line < 1) line = 1;
    if (total < 1) total = 1;
    char num[64];
    snprintf(num, sizeof(num), "%d,%d", line, total);
    g_object_set_data_full((gpointer)(uintptr_t)web, "gr-scroll-line",
                           g_strdup(num), g_free);
}

void gr_web_scroll_to_line(uint64_t web, int32_t line, int32_t total) {
    if (!web) return;
    if (line < 1) line = 1;
    if (total < 1) total = 1;
    gr_web_store_scroll_line(web, line, total);
    char js[320];
    snprintf(js, sizeof(js),
             "if(window.__grScrollToLine)window.__grScrollToLine(%d,%d);true;",
             line, total);
    webkit_web_view_evaluate_javascript((WebKitWebView *)(uintptr_t)web, js, -1,
                                        NULL, NULL, NULL, NULL, NULL);
}

void gr_web_scroll_to_fraction(uint64_t web, double fraction) {
    if (!web) return;
    WebKitWebView *wv = (WebKitWebView *)(uintptr_t)web;
    if (fraction < 0.0) fraction = 0.0;
    if (fraction > 1.0) fraction = 1.0;
    gr_web_store_scroll_fraction(web, fraction);
    char js[320];
    snprintf(js, sizeof(js),
             "window.scrollTo(0,(%.4f)*(document.documentElement.scrollHeight-window.innerHeight));true;",
             fraction);
    webkit_web_view_evaluate_javascript(wv, js, -1, NULL, NULL, NULL, NULL, NULL);
}

int32_t gr_view_top_line(uint64_t view, uint64_t buf) {
    (void)buf;
    if (!view) return 0;
    GtkTextView *tv = (GtkTextView *)(uintptr_t)view;
    struct { int x, y, width, height; } rect = {0, 0, 0, 0};
    gtk_text_view_get_visible_rect(tv, &rect);
    GtkTextIter it;
    int line_top = 0;
    gtk_text_view_get_line_at_y(tv, &it, rect.y, &line_top);
    return gtk_text_iter_get_line(&it);
}

void gr_scroll_to_line(uint64_t view, uint64_t buf, int32_t line) {
    (void)buf;
    if (!view) return;
    GtkTextView *tv = (GtkTextView *)(uintptr_t)view;
    GtkTextBuffer *b = gtk_text_view_get_buffer(tv);
    if (!b) return;
    if (line < 0) line = 0;
    GtkTextIter it;
    gtk_text_buffer_get_iter_at_offset(b, &it, 0);
    gtk_text_iter_set_line(&it, line);
    gtk_text_view_scroll_to_iter((GtkWidget *)tv, &it, 0.0, 1, 0.0, 0.0);
}

/* ---- Preview chrome widgets: spinner page, frozen-frame picture ----------- */

uint64_t gr_preview_spinner_new(void) {
    GtkWidget *box = gtk_box_new(1, 12);
    if (!box) return 0u;
    gtk_widget_set_valign(box, 3 /* CENTER */);
    gtk_widget_set_halign(box, 3 /* CENTER */);
    GtkWidget *spinner = gtk_spinner_new();
    if (spinner) {
        gtk_widget_set_size_request(spinner, 32, 32);
        gtk_spinner_start(spinner);
        gtk_box_append(box, spinner);
    }
    GtkWidget *label = gtk_label_new("Rendering preview\u2026");
    if (label) {
        gtk_widget_add_css_class(label, "dim-label");
        gtk_box_append(box, label);
    }
    return (uint64_t)(uintptr_t)box;
}

uint64_t gr_peek_spinner_new(void) {
    GtkWidget *box = gtk_box_new(1, 0);
    if (!box) return 0u;
    gtk_widget_set_valign(box, 3 /* CENTER */);
    gtk_widget_set_halign(box, 3 /* CENTER */);
    GtkWidget *spinner = gtk_spinner_new();
    if (spinner) {
        gtk_widget_set_size_request(spinner, 32, 32);
        gtk_spinner_start(spinner);
        gtk_box_append(box, spinner);
    }
    return (uint64_t)(uintptr_t)box;
}

uint64_t gr_preview_freeze_new(void) {
    GtkWidget *pic = gtk_picture_new();
    if (!pic) return 0u;
    gtk_picture_set_can_shrink(pic, 1);
    gtk_picture_set_content_fit(pic, 0 /* FILL */);
    gtk_widget_set_hexpand(pic, 1);
    gtk_widget_set_vexpand(pic, 1);
    return (uint64_t)(uintptr_t)pic;
}

/* ---- Preview context menu: drop navigation entries (§5) ------------------ */

static int gr_is_removed_menu_action(int action) {
    /* WebKitContextMenuAction: GO_BACK=10, GO_FORWARD=11, STOP=12, RELOAD=13 */
    return action == 10 || action == 11 || action == 12 || action == 13;
}

static int gr_context_menu_cb(gpointer wv, GrWebKitContextMenu *menu,
                              gpointer hit, gpointer data) {
    (void)wv; (void)hit; (void)data;
    if (!menu) return 0;
    GrGList *items = webkit_context_menu_get_items(menu);
    /* Collect first: removing while iterating the live list invalidates it. */
    GrWebKitContextMenuItem *dead[32];
    int ndead = 0;
    for (GrGList *l = items; l && ndead < 32; l = l->next) {
        GrWebKitContextMenuItem *item = (GrWebKitContextMenuItem *)l->data;
        if (item && gr_is_removed_menu_action(webkit_context_menu_item_get_stock_action(item))) {
            dead[ndead++] = item;
        }
    }
    for (int i = 0; i < ndead; i++) webkit_context_menu_remove(menu, dead[i]);
    return 0;
}

void gr_web_install_context_menu_filter(uint64_t web) {
    if (!web) return;
    g_signal_connect_data((gpointer)(uintptr_t)web, "context-menu",
                          (GCallback)gr_context_menu_cb, NULL, NULL, 0);
}

/* ---- Animated transitions ------------------------------------------------ */

void gr_stack_set_transition(uint64_t stack, int32_t type, uint32_t duration_ms) {
    if (!stack) return;
    gtk_stack_set_transition_type((GtkStack *)(uintptr_t)stack, type);
    gtk_stack_set_transition_duration((GtkStack *)(uintptr_t)stack, duration_ms);
}

void gr_revealer_set_transition(uint64_t revealer, int32_t type, uint32_t duration_ms) {
    if (!revealer) return;
    gtk_revealer_set_transition_type((GtkRevealer *)(uintptr_t)revealer, type);
    gtk_revealer_set_transition_duration((GtkRevealer *)(uintptr_t)revealer, duration_ms);
}

/* ---- Drag and drop: files/images and remote URLs ------------------------- */

static void gr_dnd_place_at(gpointer target, double x, double y) {
    GtkWidget *view = gtk_event_controller_get_widget((GtkEventController *)target);
    if (!view) return;
    GtkTextBuffer *buf = gtk_text_view_get_buffer((GtkTextView *)(uintptr_t)view);
    if (!buf) return;
    GtkTextIter it;
    if (gtk_text_view_get_iter_at_location((GtkTextView *)(uintptr_t)view, &it, (int)x, (int)y)) {
        gtk_text_buffer_place_cursor(buf, &it);
    }
}

static gboolean gr_files_drop_cb(gpointer target, const gpointer value,
                                 double x, double y, gpointer data) {
    uint32_t slot = (uint32_t)(uintptr_t)data;
    gr_dnd_place_at(target, x, y);
    GrGdkFileList *list = (GrGdkFileList *)g_value_get_boxed(value);
    GrGSList *files = list ? gdk_file_list_get_files(list) : NULL;
    if (!files) return 0;
    char joined[12000];
    size_t used = 0;
    int count = 0;
    joined[0] = 0;
    for (GrGSList *l = files; l; l = l->next) {
        GFile *f = (GFile *)l->data;
        if (!f) continue;
        char *path = g_file_get_path(f);
        if (!path) path = g_file_get_uri(f);
        if (!path) continue;
        size_t len = strlen(path);
        if (used + len + 2 < sizeof(joined)) {
            if (used > 0) { joined[used++] = '\n'; joined[used] = 0; }
            memcpy(joined + used, path, len);
            used += len;
            joined[used] = 0;
            count++;
        }
        g_free(path);
    }
    GtkWidget *w = gtk_event_controller_get_widget((GtkEventController *)target);
    if (count > 0) gr_emit_ctx(gr_ctx_of_widget(w), GR_EV_FILE_CHOSEN, slot, 1, count, joined);
    return count > 0 ? 1 : 0;
}

static gboolean gr_string_drop_cb(gpointer target, const gpointer value,
                                  double x, double y, gpointer data) {
    uint32_t slot = (uint32_t)(uintptr_t)data;
    const char *text = value ? g_value_get_string(value) : NULL;
    if (!text) return 0;
    while (*text == ' ' || *text == '\n' || *text == '\r' || *text == '\t') text++;
    if (strncmp(text, "http://", 7) != 0 && strncmp(text, "https://", 8) != 0
        && strncmp(text, "ftp://", 6) != 0) {
        return 0;
    }
    gr_dnd_place_at(target, x, y);
    GtkWidget *w = gtk_event_controller_get_widget((GtkEventController *)target);
    gr_emit_ctx(gr_ctx_of_widget(w), GR_EV_FILE_CHOSEN, slot, 2, 0, text);
    return 1;
}

void gr_view_install_dnd(uint64_t view, uint32_t slot) {
    if (!view) return;
    /* GDK_ACTION_COPY|GDK_ACTION_MOVE = 1|2 = 3 */
    uint64_t files = gtk_drop_target_new(gdk_file_list_get_type(), 3);
    if (files) {
        g_signal_connect_data((gpointer)(uintptr_t)files, "drop",
                              (GCallback)gr_files_drop_cb,
                              (gpointer)(uintptr_t)slot, NULL, 0);
        gtk_widget_add_controller((GtkWidget *)(uintptr_t)view,
                                  (GtkEventController *)(uintptr_t)files);
    }
    /* G_TYPE_STRING is fundamental type 16 shifted by 2 => 64. */
    uint64_t strings = gtk_drop_target_new((uint64_t)64, 3);
    if (strings) {
        g_signal_connect_data((gpointer)(uintptr_t)strings, "drop",
                              (GCallback)gr_string_drop_cb,
                              (gpointer)(uintptr_t)slot, NULL, 0);
        gtk_widget_add_controller((GtkWidget *)(uintptr_t)view,
                                  (GtkEventController *)(uintptr_t)strings);
    }
}

int32_t gr_file_is_image(const uint8_t *p, size_t n) {
    char *path = gr_str(p, n);
    if (!path || !path[0]) { free(path); return 0; }
    GFile *f = g_file_new_for_path(path);
    int32_t is_image = 0;
    if (f) {
        GFileInfo *info = g_file_query_info(f, "standard::content-type", 0, NULL, NULL);
        if (info) {
            const char *ct = g_file_info_get_attribute_string(info, "standard::content-type");
            if (ct && strncmp(ct, "image/", 6) == 0) is_image = 1;
            g_object_unref(info);
        }
        g_object_unref(f);
    }
    if (!is_image) {
        const char *dot = strrchr(path, '.');
        if (dot) {
            static const char *exts[] = {".png", ".jpg", ".jpeg", ".gif", ".webp",
                                         ".svg", ".bmp", ".avif", ".tif", ".tiff", NULL};
            for (int i = 0; exts[i]; i++) {
                size_t el = strlen(exts[i]);
                size_t pl = strlen(dot);
                if (pl == el && strcasecmp(dot, exts[i]) == 0) { is_image = 1; break; }
            }
        }
    }
    free(path);
    return is_image;
}

/* ---- Recently used store ------------------------------------------------- */

/* Mirrors GtkRecentData (GTK4): five strings, groups vector, private flag. */
typedef struct {
    char *display_name;
    char *description;
    char *mime_type;
    char *app_name;
    char *app_exec;
    char **groups;
    int is_private;
} GrRecentData;
extern gboolean gtk_recent_manager_add_full(GtkRecentManager *manager,
                                            const char *uri,
                                            const GrRecentData *data);

void gr_recent_add(const uint8_t *p, size_t n) {
    char *path = gr_str(p, n);
    if (!path) return;
    GFile *f = g_file_new_for_path(path);
    if (f) {
        char *uri = g_file_get_uri(f);
        if (uri) {
            /* add_item() leaves the registering application's exec NULL in
               this manually-registered GApplication setup, which makes the
               bookmark serializer hit g_markup_escape_text(NULL) under
               fatal-criticals. Supply complete metadata via add_full(). */
            char *groups[2] = { (char *)"Griffel", NULL };
            GrRecentData data;
            memset(&data, 0, sizeof(data));
            data.display_name = NULL;
            data.description = NULL;
            data.mime_type = (char *)"text/markdown";
            data.app_name = (char *)"Griffel";
            data.app_exec = (char *)"griffel %f";
            data.groups = groups;
            data.is_private = 0;
            gtk_recent_manager_add_full(gtk_recent_manager_get_default(), uri, &data);
            g_free(uri);
        }
        g_object_unref(f);
    }
    free(path);
}

void gr_recent_remove(const uint8_t *p, size_t n) {
    char *path = gr_str(p, n);
    if (!path) return;
    GFile *f = g_file_new_for_path(path);
    if (f) {
        char *uri = g_file_get_uri(f);
        if (uri) {
            gtk_recent_manager_remove_item(gtk_recent_manager_get_default(), uri);
            g_free(uri);
        }
        g_object_unref(f);
    }
    free(path);
}

static char gr_recent_buf[200000];

size_t gr_recent_list(uint8_t *out, size_t cap) {
    gr_recent_buf[0] = 0;
    size_t used = 0;
    GtkRecentManager *mgr = gtk_recent_manager_get_default();
    GrGList *items = mgr ? gtk_recent_manager_get_items(mgr) : NULL;
    for (GrGList *l = items; l; l = l->next) {
        GtkRecentInfo *info = (GtkRecentInfo *)l->data;
        if (!info) continue;
        const char *uri = gtk_recent_info_get_uri(info);
        if (!uri) { gtk_recent_info_unref(info); continue; }
        /* Prune entries whose local file disappeared. */
        if (!gtk_recent_info_exists(info)) {
            gtk_recent_manager_remove_item(mgr, uri);
            gtk_recent_info_unref(info);
            continue;
        }
        GFile *f = g_file_new_for_uri(uri);
        char *path = f ? g_file_get_path(f) : NULL;
        if (path) {
            size_t len = strlen(path);
            if (used + len + 2 < sizeof(gr_recent_buf)) {
                if (used > 0) { gr_recent_buf[used++] = '\n'; gr_recent_buf[used] = 0; }
                memcpy(gr_recent_buf + used, path, len);
                used += len;
                gr_recent_buf[used] = 0;
            }
            g_free(path);
        }
        if (f) g_object_unref(f);
        gtk_recent_info_unref(info);
    }
    if (items) g_list_free(items);
    return gr_copy_out(gr_recent_buf, out, cap);
}

/* ---- Popover show hook (reuses the slot-click event) --------------------- */

void gr_popover_connect_show(uint64_t pop, uint32_t slot) {
    if (!pop) return;
    g_signal_connect_data((gpointer)(uintptr_t)pop, "show",
                          (GCallback)gr_slot_click_cb,
                          (gpointer)(uintptr_t)slot, NULL, 0);
}

/* ---- About window -------------------------------------------------------- */

extern void adw_about_window_set_debug_info(gpointer self, const char *debug_info);
extern void adw_about_window_set_release_notes_version(gpointer self, const char *version);
extern void adw_about_window_set_release_notes(gpointer self, const char *release_notes);

void gr_about_show(uint64_t parent,
                   const uint8_t *p_name, size_t n_name,
                   const uint8_t *p_version, size_t n_version,
                   const uint8_t *p_comments, size_t n_comments,
                   const uint8_t *p_website, size_t n_website,
                   const uint8_t *p_issue, size_t n_issue,
                   const uint8_t *p_dev, size_t n_dev,
                   const uint8_t *p_copy, size_t n_copy,
                   const uint8_t *p_debug, size_t n_debug) {
    GtkWidget *d = adw_about_window_new();
    if (!d) return;
    char *name = gr_str(p_name, n_name);
    char *version = gr_str(p_version, n_version);
    char *comments = gr_str(p_comments, n_comments);
    char *website = gr_str(p_website, n_website);
    char *issue = gr_str(p_issue, n_issue);
    char *dev = gr_str(p_dev, n_dev);
    char *copy = gr_str(p_copy, n_copy);
    char *debug = gr_str(p_debug, n_debug);
    if (name) adw_about_window_set_application_name(d, name);
    adw_about_window_set_application_icon(d, "io.github.hakergeniusz.Griffel-blood");
    if (version) adw_about_window_set_version(d, version);
    if (comments) adw_about_window_set_comments(d, comments);
    if (website) adw_about_window_set_website(d, website);
    if (issue) adw_about_window_set_issue_url(d, issue);
    if (dev) {
        adw_about_window_set_developer_name(d, dev);
        const char *people[2] = { dev, NULL };
        adw_about_window_set_developers(d, people);
        adw_about_window_set_designers(d, people);
    }
    if (copy) adw_about_window_set_copyright(d, copy);
    /* GTK_LICENSE_MIT_X11 == 7 */
    adw_about_window_set_license_type(d, 7);
    if (website) adw_about_window_add_link(d, "Website", website);
    if (issue) adw_about_window_add_link(d, "Report an Issue", issue);
    adw_about_window_add_link(d, "Donate", "https://github.com/sponsors/hakergeniusz");
    adw_about_window_add_link(d, "Translate", "https://github.com/hakergeniusz/griffel");
    if (version) adw_about_window_set_release_notes_version(d, version);
    adw_about_window_set_release_notes(d,
        "<p>Initial release: editing, in-place highlighting, live preview,</p>"
        "<p>Focus and Hemingway modes, spell checking, peek popovers, export,</p>"
        "<p>snapshots and recovery.</p>");
    if (debug) adw_about_window_set_debug_info(d, debug);
    if (parent) gtk_window_set_transient_for((GtkWindow *)(uintptr_t)d,
                                             (GtkWindow *)(uintptr_t)parent);
    gtk_window_set_modal((GtkWindow *)(uintptr_t)d, 1);
    gtk_window_present((GtkWindow *)(uintptr_t)d);
    free(name); free(version); free(comments); free(website);
    free(issue); free(dev); free(copy); free(debug);
}

/* ---- Keyboard shortcuts window (GtkBuilder XML) -------------------------- */

void gr_shortcuts_show(uint64_t parent) {
    static const char *xml =
"<?xml version='1.0' encoding='UTF-8'?>"
"<interface>"
"<object class='GtkShortcutsWindow' id='griffel_shortcuts'>"
"<property name='modal'>1</property>"
"<child><object class='GtkShortcutsSection'>"
"<property name='section-name'>shortcuts</property>"
"<property name='title'>Keyboard Shortcuts</property>"
"<child><object class='GtkShortcutsGroup'>"
"<property name='title'>General</property>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>New window</property><property name='accelerator'>&lt;Primary&gt;n</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Open file</property><property name='accelerator'>&lt;Primary&gt;o</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Save</property><property name='accelerator'>&lt;Primary&gt;s</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Save As</property><property name='accelerator'>&lt;Primary&gt;&lt;Shift&gt;s</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Close document</property><property name='accelerator'>&lt;Primary&gt;w</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Quit</property><property name='accelerator'>&lt;Primary&gt;q</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Preferences</property><property name='accelerator'>&lt;Primary&gt;comma</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Toggle spell checking</property><property name='accelerator'>F7</property></object></child>"
"</object></child>"
"<child><object class='GtkShortcutsGroup'>"
"<property name='title'>Modes and View</property>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Toggle Focus Mode</property><property name='accelerator'>&lt;Primary&gt;d</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Toggle Hemingway Mode</property><property name='accelerator'>&lt;Primary&gt;t</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Toggle preview</property><property name='accelerator'>&lt;Primary&gt;p</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Toggle Code Mode</property><property name='accelerator'>F8</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Toggle fullscreen</property><property name='accelerator'>F11</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Close dialog / search</property><property name='accelerator'>Escape</property></object></child>"
"</object></child>"
"<child><object class='GtkShortcutsGroup'>"
"<property name='title'>Find and Replace</property>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Find</property><property name='accelerator'>&lt;Primary&gt;f</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Find and replace</property><property name='accelerator'>&lt;Primary&gt;h</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Next match</property><property name='accelerator'>&lt;Primary&gt;g</property></object></child>"
"</object></child>"
"<child><object class='GtkShortcutsGroup'>"
"<property name='title'>Markdown Formatting</property>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Bold</property><property name='accelerator'>&lt;Primary&gt;b</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Italic</property><property name='accelerator'>&lt;Primary&gt;i</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Bulleted list item</property><property name='accelerator'>&lt;Primary&gt;u</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Strikethrough</property><property name='accelerator'>&lt;Primary&gt;&lt;Shift&gt;d</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Horizontal rule</property><property name='accelerator'>&lt;Primary&gt;r</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Heading 1</property><property name='accelerator'>&lt;Primary&gt;1</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Heading 2</property><property name='accelerator'>&lt;Primary&gt;2</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Heading 3</property><property name='accelerator'>&lt;Primary&gt;3</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Heading 4</property><property name='accelerator'>&lt;Primary&gt;4</property></object></child>"
"</object></child>"
"<child><object class='GtkShortcutsGroup'>"
"<property name='title'>Editing</property>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Copy</property><property name='accelerator'>&lt;Primary&gt;c</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Cut</property><property name='accelerator'>&lt;Primary&gt;x</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Paste</property><property name='accelerator'>&lt;Primary&gt;v</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Select all</property><property name='accelerator'>&lt;Primary&gt;a</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Undo</property><property name='accelerator'>&lt;Primary&gt;z</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Redo</property><property name='accelerator'>&lt;Primary&gt;&lt;Shift&gt;z</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Indent / smart list</property><property name='accelerator'>Tab</property></object></child>"
"<child><object class='GtkShortcutsShortcut'><property name='title'>Outdent / smart list</property><property name='accelerator'>&lt;Shift&gt;Tab</property></object></child>"
"</object></child>"
"</object></child>"
"</object>"
"</interface>";
    GtkBuilder *builder = gtk_builder_new_from_string(xml, -1);
    if (!builder) return;
    GObject *win = gtk_builder_get_object(builder, "griffel_shortcuts");
    if (win) {
        if (parent) gtk_window_set_transient_for((GtkWindow *)win,
                                                 (GtkWindow *)(uintptr_t)parent);
        gtk_window_set_modal((GtkWindow *)win, 1);
        gtk_window_present((GtkWindow *)win);
    }
    g_object_unref(builder);
}
