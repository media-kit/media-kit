// This file is a part of media_kit
// (https://github.com/media-kit/media-kit).
//
// Copyright © 2021 & onwards, Hitesh Kumar Saini <saini123hitesh@gmail.com>.
// All rights reserved.
// Use of this source code is governed by MIT license that can be found in the
// LICENSE file.

#include "include/media_kit_video/texture_sw.h"

struct _TextureSW {
  FlPixelBufferTexture parent_instance;
  guint32 current_width;
  guint32 current_height;
  // Guards |video_output|, which is cleared by |texture_sw_detach|.
  GMutex mutex;
  VideoOutput* video_output;
  // Owned by the texture, so that it stays valid for as long as Flutter holds
  // a reference to the texture, even after the |VideoOutput| is disposed.
  guint8* pixel_buffer;
};

G_DEFINE_TYPE(TextureSW, texture_sw, fl_pixel_buffer_texture_get_type())

static void texture_sw_init(TextureSW* self) {
  self->current_width = 1;
  self->current_height = 1;
  self->video_output = NULL;
  g_mutex_init(&self->mutex);
  self->pixel_buffer = g_new0(guint8, SW_RENDERING_PIXEL_BUFFER_SIZE);
}

static void texture_sw_dispose(GObject* object) {
  G_OBJECT_CLASS(texture_sw_parent_class)->dispose(object);
}

static void texture_sw_finalize(GObject* object) {
  TextureSW* self = TEXTURE_SW(object);
  g_free(self->pixel_buffer);
  self->pixel_buffer = NULL;
  g_mutex_clear(&self->mutex);
  G_OBJECT_CLASS(texture_sw_parent_class)->finalize(object);
}

static void texture_sw_class_init(TextureSWClass* klass) {
  FL_PIXEL_BUFFER_TEXTURE_CLASS(klass)->copy_pixels = texture_sw_copy_pixels;
  G_OBJECT_CLASS(klass)->dispose = texture_sw_dispose;
  G_OBJECT_CLASS(klass)->finalize = texture_sw_finalize;
}

TextureSW* texture_sw_new(VideoOutput* video_output) {
  TextureSW* self = TEXTURE_SW(g_object_new(texture_sw_get_type(), NULL));
  self->video_output = video_output;
  return self;
}

guint8* texture_sw_get_pixel_buffer(TextureSW* self) {
  return self->pixel_buffer;
}

void texture_sw_detach(TextureSW* self) {
  g_mutex_lock(&self->mutex);
  self->video_output = NULL;
  g_mutex_unlock(&self->mutex);
}

gboolean texture_sw_copy_pixels(FlPixelBufferTexture* texture,
                                const guint8** buffer,
                                guint32* width,
                                guint32* height,
                                GError** error) {
  TextureSW* self = TEXTURE_SW(texture);
  g_mutex_lock(&self->mutex);
  VideoOutput* video_output = self->video_output;
  if (video_output == NULL) {
    // The |VideoOutput| is disposed. Keep showing the last frame.
    *buffer = self->pixel_buffer;
    *width = self->current_width;
    *height = self->current_height;
    g_mutex_unlock(&self->mutex);
    return TRUE;
  }
  gint32 required_width = (guint32)video_output_get_width(video_output);
  gint32 required_height = (guint32)video_output_get_height(video_output);
  if (required_width > 0 && required_height > 0) {
    guint8* pixel_buffer = self->pixel_buffer;
    if (self->current_width != required_width ||
        self->current_height != required_height) {
      self->current_width = required_width;
      self->current_height = required_height;
      // Notify Flutter about the change in texture's dimensions.
      video_output_notify_texture_update(video_output);
    }
    *buffer = pixel_buffer;
    *width = required_width;
    *height = required_height;
  }
  g_mutex_unlock(&self->mutex);
  return TRUE;
}
