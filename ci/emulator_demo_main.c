#include "main_prod.inc"

static void demo_show_primary_quick(void *context) {
  AutoPebbleWindow *window = initQuickScreen();
  AutoPebbleQuickScreen *screen = getCurrentAutoPebbleQuickScreen();

  screen->labelTitle = resetString(screen->labelTitle, "Control Hub");
  screen->labelTop = resetString(screen->labelTop, "Bedroom & Hallway Lights");
  screen->labelMiddle = resetString(screen->labelMiddle, "Open the Garage Door");
  screen->labelBottom = resetString(screen->labelBottom, "Upstairs Climate Control");

  screen->actionTop = resetString(screen->actionTop, "CI_SINGLE_UP");
  screen->longActionTop = resetString(screen->longActionTop, "CI_LONG_UP");
  screen->multiActionTop = resetString(screen->multiActionTop, "CI_MULTI_UP");
  screen->actionMiddle = resetString(screen->actionMiddle, "CI_SINGLE_SELECT");
  screen->actionBottom = resetString(screen->actionBottom, "CI_SINGLE_DOWN");

  /* Exercise the real production renderer on the active emulator platform. */
  finishQuickScreen(window);
  if (screen->actionBar) {
    APP_LOG(APP_LOG_LEVEL_INFO, "CI_NATIVE_ACTIONBAR_ACTIVE");
  } else {
    APP_LOG(APP_LOG_LEVEL_INFO, "CI_NATIVE_ACTIONBAR_INACTIVE");
  }
  APP_LOG(APP_LOG_LEVEL_INFO, "CI_PRIMARY_READY");
}

static void demo_show_secondary_quick(void *context) {
  AutoPebbleWindow *window = initQuickScreen();
  AutoPebbleQuickScreen *screen = getCurrentAutoPebbleQuickScreen();

  /* Intentionally omit the title so this also covers the no-title layout. */
  screen->labelTop = resetString(screen->labelTop, "Secondary Up");
  screen->labelMiddle = resetString(screen->labelMiddle, "Secondary Select");
  screen->labelBottom = resetString(screen->labelBottom, "Secondary Down");
  screen->actionMiddle = resetString(screen->actionMiddle, "CI_SECOND_SELECT");

  finishQuickScreen(window);
  APP_LOG(APP_LOG_LEVEL_INFO, "CI_SECONDARY_READY");
}


static void demo_show_media_volume_quick(void *context) {
  AutoPebbleWindow *window = initQuickScreen();
  AutoPebbleQuickScreen *screen = getCurrentAutoPebbleQuickScreen();

  /* Reproduce the first physical-PT2 clipping report closely enough to catch
     baseline/descender regressions in the emulator artifact set. */
  screen->labelTitle = resetString(screen->labelTitle, "Media Volume");
  screen->labelTop = resetString(screen->labelTop, "+5%");
  screen->labelMiddle = resetString(screen->labelMiddle, "Nothing Playing · --%");
  screen->labelBottom = resetString(screen->labelBottom, "-5%");

  finishQuickScreen(window);
  APP_LOG(APP_LOG_LEVEL_INFO, "CI_MEDIA_VOLUME_READY");
}


static void demo_show_text_screen(void *context) {
  AutoPebbleWindow *window = initTextScreen();
  AutoPebbleTextScreen *screen = (AutoPebbleTextScreen *)getAutoPebbleItem(window);

  screen->labelTitle = resetString(screen->labelTitle, "Physical PT2 Text");
  screen->labelText = resetString(screen->labelText,
      "Descender check: Playing, paging, volume, glyphs. "
      "This body is intentionally long enough to exercise the native PT2 "
      "paging-aware Text Screen layout without changing the production path.");

  finishTextScreen(window);
  APP_LOG(APP_LOG_LEVEL_INFO, "CI_TEXT_SCREEN_READY");
}

static void demo_show_list_screen(void *context) {
  AutoPebbleWindow *window = initList();
  AutoPebbleList *screen = (AutoPebbleList *)getAutoPebbleItem(window);

  screen->headerText = resetString(screen->headerText, "Control Hub");
  screen->labels = setItemInArray(screen->labels, 30, 0, "Sleep");
  screen->labels = setItemInArray(screen->labels, 30, 1, "Phones");
  screen->labels = setItemInArray(screen->labels, 30, 2, "Audio & Media");
  screen->labels = setItemInArray(screen->labels, 30, 3, "A deliberately long list label");
  screen->size = 4;

  finishList(window);
  APP_LOG(APP_LOG_LEVEL_INFO, "CI_LIST_SCREEN_READY");
}

/* Invoke the production inbox handler with separate real dictionaries.
 * The keeper prevents the test from exiting the emulator app when a partial
 * screen is removed. This is a deterministic lifecycle test, not a radio test. */
static void demo_inbox(bool start, bool end, int32_t id) {
  uint8_t bytes[256];
  DictionaryIterator writer, reader;
  dict_write_begin(&writer, bytes, sizeof(bytes));
  if (start) {
    dict_write_int16(&writer, PEBBLE_SCREEN_TYPE, PEBBLE_SCREEN_TYPE_LIST);
    dict_write_int32(&writer, PEBBLE_SCREEN_ID, id);
    dict_write_cstring(&writer, PEBBLE_COMMAND_HEADER, "Lifecycle test");
    dict_write_cstring(&writer, 0, "First row");
  } else {
    dict_write_cstring(&writer, 1, "Second row");
  }
  if (end) {
    dict_write_int16(&writer, PEBBLE_COMMAND_SIZE, 2);
    dict_write_uint8(&writer, PEBBLE_COMMAND_END, 1);
  }
  uint32_t size = dict_write_end(&writer);
  dict_read_begin_from_buffer(&reader, bytes, size);
  in_received_handler(&reader, NULL);
}

static void demo_lifecycle(void *context) {
  firstWindow = false;
  demo_inbox(true, false, 81001);
  bool ok = receivingCommand && autoPebbleWindow &&
            autoPebbleWindow->id == 81001;
  if (!ok) goto done;
  window_stack_pop(false);
  Window *previous = window_stack_get_top_window();
  ok = !receivingCommand && !autoPebbleWindow;
  demo_inbox(false, true, 0);
  ok = ok && !receivingCommand && window_stack_get_top_window() == previous;
  demo_inbox(true, false, 81002);
  ok = ok && receivingCommand && autoPebbleWindow && autoPebbleWindow->id == 81002;
  demo_inbox(false, true, 0);
  AutoPebbleWindow *current = getCurrentAutoPebbleWindow();
  ok = ok && !receivingCommand && !autoPebbleWindow && current && current->id == 81002;
  if (current && current->type == PEBBLE_SCREEN_TYPE_LIST) {
    AutoPebbleList *list = (AutoPebbleList *)getAutoPebbleItem(current);
    ok = ok && list->size == 2 && list->labels[1] &&
         strcmp(list->labels[1], "Second row") == 0;
  } else ok = false;

  /* Exercise the actual Audio navigation ordering: an explicit Back
   * from a Quick Screen sends a refreshed parent List with the same ID.
   * If the List arrives before the ACK, remove only the old Quick Screen. */
  AutoPebbleWindow *origin = initQuickScreen();
  setPendingBackWindow(origin->window);
  int beforeRefresh = getWindowsCount();
  demo_inbox(true, false, 81002);
  demo_inbox(false, true, 0);
  AutoPebbleWindow *refreshed = getCurrentAutoPebbleWindow();
  ok = ok && refreshed && refreshed->id == 81002 &&
       getWindowsCount() == beforeRefresh;

  uint8_t bytes[64];
  DictionaryIterator writer, reader;
  dict_write_begin(&writer, bytes, sizeof(bytes));
  dict_write_cstring(&writer, PEBBLE_PHONE_COMMAND, "CI_BACK_ACK");
  uint32_t size = dict_write_end(&writer);
  dict_read_begin_from_buffer(&reader, bytes, size);
  out_sent_handler(&reader, NULL);
  ok = ok && getCurrentAutoPebbleWindow() == refreshed &&
       getWindowsCount() == beforeRefresh - 1 &&
       takePendingBackWindow() == NULL;

  /* Failure clears a pending Back without popping the target. */
  AutoPebbleWindow *newer = initQuickScreen();
  setPendingBackWindow(newer->window);
  dict_read_begin_from_buffer(&reader, bytes, size);
  out_failed_handler(&reader, APP_MSG_SEND_TIMEOUT, NULL);
  ok = ok && takePendingBackWindow() == NULL &&
       window_stack_get_top_window() == newer->window;

  /* ACK before a parent refresh removes the originating top window. */
  setPendingBackWindow(newer->window);
  dict_read_begin_from_buffer(&reader, bytes, size);
  out_sent_handler(&reader, NULL);
  ok = ok && getCurrentAutoPebbleWindow() == refreshed &&
       getWindowsCount() == beforeRefresh - 1 &&
       takePendingBackWindow() == NULL;

  /* A user-closed origin invalidates its pending ACK. */
  AutoPebbleWindow *closed = initQuickScreen();
  setPendingBackWindow(closed->window);
  window_stack_pop(false);
  dict_read_begin_from_buffer(&reader, bytes, size);
  out_sent_handler(&reader, NULL);
  ok = ok && getCurrentAutoPebbleWindow() == refreshed &&
       getWindowsCount() == beforeRefresh - 1 &&
       takePendingBackWindow() == NULL;

  /* A discarded incoming packet must not leave an assembly target active. */
  demo_inbox(true, false, 81003);
  in_dropped_handler(APP_MSG_BUFFER_OVERFLOW, NULL);
  Window *dropped = window_stack_get_top_window();
  demo_inbox(false, true, 0);
  ok = ok && !receivingCommand && !autoPebbleWindow &&
       window_stack_get_top_window() == dropped;
done:
  if (ok) APP_LOG(APP_LOG_LEVEL_INFO, "CI_LIFECYCLE_PASS");
  else APP_LOG(APP_LOG_LEVEL_ERROR, "CI_LIFECYCLE_FAIL");
}

/* Use real protocol dictionaries, with RememberPosition in the final packet. */
static void demo_position_list(int32_t id, bool remember, uint16_t rows) {
  uint8_t bytes[256];
  DictionaryIterator writer, reader;
  dict_write_begin(&writer, bytes, sizeof(bytes));
  dict_write_int16(&writer, PEBBLE_SCREEN_TYPE, PEBBLE_SCREEN_TYPE_LIST);
  dict_write_int32(&writer, PEBBLE_SCREEN_ID, id);
  dict_write_cstring(&writer, PEBBLE_COMMAND_HEADER, "Selection test");
  dict_write_cstring(&writer, 0, "First row");
  uint32_t size = dict_write_end(&writer);
  dict_read_begin_from_buffer(&reader, bytes, size);
  in_received_handler(&reader, NULL);
  dict_write_begin(&writer, bytes, sizeof(bytes));
  if (rows > 1) dict_write_cstring(&writer, 1, "Second row");
  if (rows > 2) dict_write_cstring(&writer, 2, "Third row");
  dict_write_int16(&writer, PEBBLE_COMMAND_SIZE, rows);
  if (remember) dict_write_uint8(&writer, PEBBLE_KEEP_LIST_POSITION, 1);
  dict_write_uint8(&writer, PEBBLE_COMMAND_END, 1);
  size = dict_write_end(&writer);
  dict_read_begin_from_buffer(&reader, bytes, size);
  in_received_handler(&reader, NULL);
}

static uint16_t demo_selected_row(void) {
  AutoPebbleWindow *window = getCurrentAutoPebbleWindow();
  if (!window || window->type != PEBBLE_SCREEN_TYPE_LIST) return UINT16_MAX;
  AutoPebbleList *list = (AutoPebbleList *)getAutoPebbleItem(window);
  return menu_layer_get_selected_index(list->menuLayer).row;
}

static void demo_select_row(uint16_t row) {
  AutoPebbleList *list = getCurrentAutoPebbleList();
  menu_layer_set_selected_index(list->menuLayer, (MenuIndex){.section=0, .row=row}, MenuRowAlignTop, false);
}

static void demo_selection(void *context) {
  bool ok = true;
  /* A refreshed list must not inherit row 2 from another list. */
  demo_position_list(82001, false, 3);
  ok = ok && demo_selected_row() == 0;
  demo_position_list(82002, false, 3);
  demo_select_row(2);
  ok = ok && demo_selected_row() == 2;
  demo_position_list(82001, true, 3);
  ok = ok && demo_selected_row() == 0;

  /* Nonzero selection must also survive replacement under a Quick Screen. */
  demo_select_row(1);
  ok = ok && demo_selected_row() == 1;
  AutoPebbleWindow *quick = initQuickScreen();
  demo_position_list(82001, true, 3);
  ok = ok && demo_selected_row() == 1;
  window_stack_remove(quick->window, false);
  ok = ok && demo_selected_row() == 1;

  /* A shortened menu clamps a saved row; fresh entry explicitly resets. */
  demo_select_row(2);
  demo_position_list(82001, true, 2);
  ok = ok && demo_selected_row() == 1;
  demo_position_list(82001, false, 3);
  ok = ok && demo_selected_row() == 0;
  demo_select_row(2);
  demo_position_list(82003, true, 3);
  ok = ok && demo_selected_row() == 0;
  if (ok) APP_LOG(APP_LOG_LEVEL_INFO, "CI_SELECTION_PASS");
  else APP_LOG(APP_LOG_LEVEL_ERROR, "CI_SELECTION_FAIL");
}

int main(void) {
  Window *keeper = window_create();
  window_stack_push(keeper, false);

  /* The real click handlers send AppMessage actions. Opening AppMessage keeps
     those sends on the production path while the emulator test remains
     independent of Bluetooth/phone state and production init(). */
  app_message_open(256, 256);

  /* pebble install launches the app before CI attaches `pebble logs`. Keep the
     first screen comfortably after logger attachment, then leave a generous
     interaction window before stacking the secondary screen. */
  app_timer_register(7000, demo_show_primary_quick, NULL);
  app_timer_register(22000, demo_show_secondary_quick, NULL);
  app_timer_register(32000, demo_show_media_volume_quick, NULL);
  app_timer_register(42000, demo_show_text_screen, NULL);
  app_timer_register(52000, demo_show_list_screen, NULL);
  app_timer_register(57000, demo_lifecycle, NULL);
  app_timer_register(59500, demo_selection, NULL);

  app_event_loop();
  window_destroy(keeper);
  return 0;
}
