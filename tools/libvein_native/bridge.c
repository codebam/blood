// SPDX-License-Identifier: MIT
// Audited native bridge for Vein (cb69579c) and Artery (643590b) C shims.
// Generated from the pinned Blood extern service declarations; see tools/libvein_native/README.md.
// Every wrapper takes and returns only 64-bit scalar words; no host pointer or C struct
// is ever exchanged with generated application Rust.
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "vein_abi.h"
#include "vein_loop.h"
#include "vein_session_udev.h"
#include "vein_input.h"
#include "vein_drm_gbm.h"
#include "vein_gles.h"
#include "vein_vulkan.h"
#include "vein_nested.h"
#include "vein_xwayland.h"
#include "artery_sys.h"
#include "artery_pipewire.h"
#include "artery_dbus.h"

// Prototypes the pinned headers omit (definitions live in the pinned shims).
uint64_t vein_probe_abi(void);
int32_t artery_sys_random_bytes(uint8_t *out_buf, size_t len);
int32_t artery_sys_write_private_file(const char *path, const uint8_t *buf, size_t len);
int32_t artery_dbus_close_fds(const int32_t *fds, size_t fd_count);

static uint64_t bridge_u64(const uint64_t *w, size_t *k, size_t word_count) {
    if (*k >= word_count) { fprintf(stderr, "blood_vein_native: word overflow\n"); abort(); }
    return w[(*k)++];
}

static float bridge_f32(uint64_t bits) { uint32_t b = (uint32_t)bits; float v; memcpy(&v, &b, sizeof v); return v; }
static double bridge_f64(uint64_t bits) { uint64_t b = bits; double v; memcpy(&v, &b, sizeof v); return v; }

static uint64_t bridge_bits_f32(float v) { uint32_t b; memcpy(&b, &v, sizeof b); return (uint64_t)b; }
static uint64_t bridge_bits_f64(double v) { uint64_t b; memcpy(&b, &v, sizeof b); return b; }

// Descriptor ownership handoff with the trusted host crate's owner map. The
// bridge only registers a fresh descriptor whose ownership it hands to Blood,
// and only forgets one the pinned shim is about to consume or close.
extern void blood_rust_host_track_fd(int32_t fd);
extern void blood_rust_host_forget_fd(int32_t fd);
static void bridge_track_fd(int32_t fd) { if (fd >= 0) blood_rust_host_track_fd(fd); }
static void bridge_forget_fd(int32_t fd) { if (fd >= 0) blood_rust_host_forget_fd(fd); }

static uint64_t bridge_call_vein_probe_abi(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(vein_probe_abi());
    return r;
}

static uint64_t bridge_call_vein_wl_display_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(vein_wl_display_create());
    return r;
}

static uint64_t bridge_call_vein_wl_display_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_wl_display_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_display_add_socket(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_display_add_socket(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_wl_display_add_socket_auto(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_display_add_socket_auto(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_wl_display_get_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_display_get_fd(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_client_create_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_client_create_fd(a0, a1, a2));
    if (r != 0) bridge_forget_fd(a1);
    return r;
}

static uint64_t bridge_call_vein_wl_client_set_caps(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    vein_wl_client_set_caps(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_client_get_creds(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    VeinClientCreds a1; memset(&a1, 0, sizeof a1);
a1.cap_mask = (uint32_t)bridge_u64(w, &k, word_count);
a1.pid = (int32_t)bridge_u64(w, &k, word_count);
a1.uid = (uint32_t)bridge_u64(w, &k, word_count);
a1.gid = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_client_get_creds(a0, &a1));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.cap_mask);
w[ob1 + 1] = (uint64_t)(a1.pid);
w[ob1 + 2] = (uint64_t)(a1.uid);
w[ob1 + 3] = (uint64_t)(a1.gid);
    }
    return r;
}

static uint64_t bridge_call_vein_wl_client_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_wl_client_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_global_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_global_create(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_wl_global_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    vein_wl_global_destroy(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_set_default_output(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    vein_wl_set_default_output(a0, a1, a2, a3);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_set_dmabuf_feedback(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a3 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a5 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    vein_wl_set_dmabuf_feedback(a0, a1, a2, a3, a4, a5, a6);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_add_output_global(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a8 = (int32_t)bridge_u64(w, &k, word_count);
    void *a9 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a10 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_add_output_global(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10));
    return r;
}

static uint64_t bridge_call_vein_wl_set_output_scale(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    vein_wl_set_output_scale(a0, a1, a2);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_set_output_hdr(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    vein_wl_set_output_hdr(a0, a1, a2);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_set_surface_output(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_wl_set_surface_output(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_obj_color_id(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_obj_color_id(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_obj_output_id(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_obj_output_id(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_upsert_toplevel_snap(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    vein_wl_upsert_toplevel_snap(a0, a1, a2, a3);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_remove_toplevel_snap(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_wl_remove_toplevel_snap(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_obj_window_id(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_obj_window_id(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_dispatch_once(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_dispatch_once(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_wl_flush_clients(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_wl_flush_clients(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_event_count(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_event_count(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_pop_event(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    VeinWlEvent a1; memset(&a1, 0, sizeof a1);
a1.kind = (uint32_t)bridge_u64(w, &k, word_count);
a1.iface_idx = (uint32_t)bridge_u64(w, &k, word_count);
a1.opcode = (uint32_t)bridge_u64(w, &k, word_count);
a1.version = (uint32_t)bridge_u64(w, &k, word_count);
a1.client_id = (uint64_t)bridge_u64(w, &k, word_count);
a1.obj_id = (uint64_t)bridge_u64(w, &k, word_count);
a1.new_obj_id = (uint64_t)bridge_u64(w, &k, word_count);
a1.global_id = (uint32_t)bridge_u64(w, &k, word_count);
a1.arg_count = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i1_args = 0; i1_args < 8; i1_args++) {
a1.args[i1_args].kind = (uint32_t)bridge_u64(w, &k, word_count);
a1.args[i1_args].iface_idx = (uint32_t)bridge_u64(w, &k, word_count);
a1.args[i1_args].i = (int32_t)bridge_u64(w, &k, word_count);
a1.args[i1_args].u = (uint32_t)bridge_u64(w, &k, word_count);
a1.args[i1_args].fixed_raw = (int32_t)bridge_u64(w, &k, word_count);
a1.args[i1_args].obj_id = (uint64_t)bridge_u64(w, &k, word_count);
a1.args[i1_args].offset = (uint32_t)bridge_u64(w, &k, word_count);
a1.args[i1_args].len = (uint32_t)bridge_u64(w, &k, word_count);
a1.args[i1_args].fd = (int32_t)bridge_u64(w, &k, word_count);
a1.args[i1_args]._pad = (uint32_t)bridge_u64(w, &k, word_count);
}
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a3 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_pop_event(a0, &a1, a2, a3));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.kind);
w[ob1 + 1] = (uint64_t)(a1.iface_idx);
w[ob1 + 2] = (uint64_t)(a1.opcode);
w[ob1 + 3] = (uint64_t)(a1.version);
w[ob1 + 4] = (uint64_t)(a1.client_id);
w[ob1 + 5] = (uint64_t)(a1.obj_id);
w[ob1 + 6] = (uint64_t)(a1.new_obj_id);
w[ob1 + 7] = (uint64_t)(a1.global_id);
w[ob1 + 8] = (uint64_t)(a1.arg_count);
for (size_t i1_args = 0; i1_args < 8; i1_args++) {
w[ob1 + 9 + (int64_t)i1_args * 10 + 0] = (uint64_t)(a1.args[i1_args].kind);
w[ob1 + 9 + (int64_t)i1_args * 10 + 1] = (uint64_t)(a1.args[i1_args].iface_idx);
w[ob1 + 9 + (int64_t)i1_args * 10 + 2] = (uint64_t)(a1.args[i1_args].i);
w[ob1 + 9 + (int64_t)i1_args * 10 + 3] = (uint64_t)(a1.args[i1_args].u);
w[ob1 + 9 + (int64_t)i1_args * 10 + 4] = (uint64_t)(a1.args[i1_args].fixed_raw);
w[ob1 + 9 + (int64_t)i1_args * 10 + 5] = (uint64_t)(a1.args[i1_args].obj_id);
w[ob1 + 9 + (int64_t)i1_args * 10 + 6] = (uint64_t)(a1.args[i1_args].offset);
w[ob1 + 9 + (int64_t)i1_args * 10 + 7] = (uint64_t)(a1.args[i1_args].len);
w[ob1 + 9 + (int64_t)i1_args * 10 + 8] = (uint64_t)(a1.args[i1_args].fd);
w[ob1 + 9 + (int64_t)i1_args * 10 + 9] = (uint64_t)(a1.args[i1_args]._pad);
}
    }
    return r;
}

static uint64_t bridge_call_vein_wl_resource_create_server(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_resource_create_server(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_wl_resource_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_wl_resource_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_post_event(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a5 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_post_event(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_vein_wl_post_error(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    vein_wl_post_error(a0, a1, a2);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_post_no_memory(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_wl_post_no_memory(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_wl_obj_version(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_obj_version(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_obj_iface(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_obj_iface(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_obj_client(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_obj_client(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_shm_init(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_shm_init(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_shm_copy_buffer(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    VeinShmCopyMeta a3; memset(&a3, 0, sizeof a3);
a3.width = (uint32_t)bridge_u64(w, &k, word_count);
a3.height = (uint32_t)bridge_u64(w, &k, word_count);
a3.stride = (uint32_t)bridge_u64(w, &k, word_count);
a3.format = (uint32_t)bridge_u64(w, &k, word_count);
a3.offset = (int32_t)bridge_u64(w, &k, word_count);
a3.data_len = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_shm_copy_buffer(a0, a1, a2, &a3));
    {
        size_t ob3 = o3;
w[ob3 + 0] = (uint64_t)(a3.width);
w[ob3 + 1] = (uint64_t)(a3.height);
w[ob3 + 2] = (uint64_t)(a3.stride);
w[ob3 + 3] = (uint64_t)(a3.format);
w[ob3 + 4] = (uint64_t)(a3.offset);
w[ob3 + 5] = (uint64_t)(a3.data_len);
    }
    return r;
}

static uint64_t bridge_call_vein_wl_shm_buffer_meta(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    VeinShmCopyMeta a1; memset(&a1, 0, sizeof a1);
a1.width = (uint32_t)bridge_u64(w, &k, word_count);
a1.height = (uint32_t)bridge_u64(w, &k, word_count);
a1.stride = (uint32_t)bridge_u64(w, &k, word_count);
a1.format = (uint32_t)bridge_u64(w, &k, word_count);
a1.offset = (int32_t)bridge_u64(w, &k, word_count);
a1.data_len = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_shm_buffer_meta(a0, &a1));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.width);
w[ob1 + 1] = (uint64_t)(a1.height);
w[ob1 + 2] = (uint64_t)(a1.stride);
w[ob1 + 3] = (uint64_t)(a1.format);
w[ob1 + 4] = (uint64_t)(a1.offset);
w[ob1 + 5] = (uint64_t)(a1.data_len);
    }
    return r;
}

static uint64_t bridge_call_vein_wl_shm_buffer_size(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_shm_buffer_size(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_shm_write_buffer(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_shm_write_buffer(a0, a1, a2, a3, a4, a5, a6, a7));
    return r;
}

static uint64_t bridge_call_vein_wl_create_memfd_with_bytes(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a1 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_create_memfd_with_bytes(a0, a1));
    bridge_track_fd((int32_t)r);
    return r;
}

static uint64_t bridge_call_vein_wl_fd_is_unix_listening_socket(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_fd_is_unix_listening_socket(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_fd_is_watchable_close_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_wl_fd_is_watchable_close_fd(a0));
    return r;
}

static uint64_t bridge_call_vein_wl_close_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    bridge_forget_fd(a0);
    vein_wl_close_fd(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_test_socketpair_client_run(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_test_socketpair_client_run(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_seat_open(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(vein_seat_open());
    return r;
}

static uint64_t bridge_call_vein_seat_close(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_seat_close(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_seat_get_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_get_fd(a0));
    return r;
}

static uint64_t bridge_call_vein_seat_dispatch(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_dispatch(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_seat_switch_session(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_switch_session(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_seat_open_device(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_open_device(a0, a1, &a2));
    bridge_track_fd(a2);
    w[o2] = (uint64_t)a2;
    return r;
}

static uint64_t bridge_call_vein_seat_close_device(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_close_device(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_seat_pop_event(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    VeinSeatEvent a1; memset(&a1, 0, sizeof a1);
a1.kind = (uint32_t)bridge_u64(w, &k, word_count);
a1._pad = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_pop_event(a0, &a1));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.kind);
w[ob1 + 1] = (uint64_t)(a1._pad);
    }
    return r;
}

static uint64_t bridge_call_vein_seat_name(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_name(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_seat_is_active(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_is_active(a0));
    return r;
}

static uint64_t bridge_call_vein_seat_socketpair_unix(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    size_t o0 = k;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_socketpair_unix(&a0, &a1));
    bridge_track_fd(a0);
    bridge_track_fd(a1);
    w[o0] = (uint64_t)a0;
    w[o1] = (uint64_t)a1;
    return r;
}

static uint64_t bridge_call_vein_seat_fd_read(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_fd_read(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_seat_fd_write(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_fd_write(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_seat_fd_write_with_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_seat_fd_write_with_fd(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_seat_fd_close(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    bridge_forget_fd(a0);
    vein_seat_fd_close(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_udev_enum_drm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    size_t o0 = k;
    uint64_t n0 = bridge_u64(w, &k, word_count);
    VeinUdevDevice *a0 = (VeinUdevDevice *)calloc(n0 ? (size_t)n0 : 1, sizeof(VeinUdevDevice));
    if (!a0) abort();
    for (size_t i0 = 0; i0 < (size_t)n0; i0++) {
a0[i0].devnum = (uint64_t)bridge_u64(w, &k, word_count);
a0[i0].kind = (uint32_t)bridge_u64(w, &k, word_count);
a0[i0].boot_vga = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i0_devnode = 0; i0_devnode < 128; i0_devnode++) {
a0[i0].devnode[i0_devnode] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i0_sysname = 0; i0_sysname < 64; i0_sysname++) {
a0[i0].sysname[i0_sysname] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i0_syspath = 0; i0_syspath < 256; i0_syspath++) {
a0[i0].syspath[i0_syspath] = (uint8_t)bridge_u64(w, &k, word_count);
}
    }
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_udev_enum_drm(a0, a1));
    for (size_t i0 = 0; i0 < (size_t)n0; i0++) {
        size_t ob0 = o0 + 1 + i0 * 451;
    w[ob0 + 0] = (uint64_t)(a0[i0].devnum);
    w[ob0 + 1] = (uint64_t)(a0[i0].kind);
    w[ob0 + 2] = (uint64_t)(a0[i0].boot_vga);
    for (size_t i0_devnode = 0; i0_devnode < 128; i0_devnode++) {
    w[ob0 + 3 + (int64_t)i0_devnode * 1] = (uint64_t)(a0[i0].devnode[i0_devnode]);
    }
    for (size_t i0_sysname = 0; i0_sysname < 64; i0_sysname++) {
    w[ob0 + 131 + (int64_t)i0_sysname * 1] = (uint64_t)(a0[i0].sysname[i0_sysname]);
    }
    for (size_t i0_syspath = 0; i0_syspath < 256; i0_syspath++) {
    w[ob0 + 195 + (int64_t)i0_syspath * 1] = (uint64_t)(a0[i0].syspath[i0_syspath]);
    }
    }
    free(a0);
    return r;
}

static uint64_t bridge_call_vein_udev_enum_input(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    size_t o0 = k;
    uint64_t n0 = bridge_u64(w, &k, word_count);
    VeinUdevDevice *a0 = (VeinUdevDevice *)calloc(n0 ? (size_t)n0 : 1, sizeof(VeinUdevDevice));
    if (!a0) abort();
    for (size_t i0 = 0; i0 < (size_t)n0; i0++) {
a0[i0].devnum = (uint64_t)bridge_u64(w, &k, word_count);
a0[i0].kind = (uint32_t)bridge_u64(w, &k, word_count);
a0[i0].boot_vga = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i0_devnode = 0; i0_devnode < 128; i0_devnode++) {
a0[i0].devnode[i0_devnode] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i0_sysname = 0; i0_sysname < 64; i0_sysname++) {
a0[i0].sysname[i0_sysname] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i0_syspath = 0; i0_syspath < 256; i0_syspath++) {
a0[i0].syspath[i0_syspath] = (uint8_t)bridge_u64(w, &k, word_count);
}
    }
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_udev_enum_input(a0, a1));
    for (size_t i0 = 0; i0 < (size_t)n0; i0++) {
        size_t ob0 = o0 + 1 + i0 * 451;
    w[ob0 + 0] = (uint64_t)(a0[i0].devnum);
    w[ob0 + 1] = (uint64_t)(a0[i0].kind);
    w[ob0 + 2] = (uint64_t)(a0[i0].boot_vga);
    for (size_t i0_devnode = 0; i0_devnode < 128; i0_devnode++) {
    w[ob0 + 3 + (int64_t)i0_devnode * 1] = (uint64_t)(a0[i0].devnode[i0_devnode]);
    }
    for (size_t i0_sysname = 0; i0_sysname < 64; i0_sysname++) {
    w[ob0 + 131 + (int64_t)i0_sysname * 1] = (uint64_t)(a0[i0].sysname[i0_sysname]);
    }
    for (size_t i0_syspath = 0; i0_syspath < 256; i0_syspath++) {
    w[ob0 + 195 + (int64_t)i0_syspath * 1] = (uint64_t)(a0[i0].syspath[i0_syspath]);
    }
    }
    free(a0);
    return r;
}

static uint64_t bridge_call_vein_udev_monitor_open(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_udev_monitor_open(a0));
    return r;
}

static uint64_t bridge_call_vein_udev_monitor_close(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_udev_monitor_close(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_udev_monitor_get_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_udev_monitor_get_fd(a0));
    return r;
}

static uint64_t bridge_call_vein_udev_monitor_pop_event(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    VeinUdevEvent a1; memset(&a1, 0, sizeof a1);
a1.action = (uint32_t)bridge_u64(w, &k, word_count);
a1.kind = (uint32_t)bridge_u64(w, &k, word_count);
a1.devnum = (uint64_t)bridge_u64(w, &k, word_count);
a1.boot_vga = (uint32_t)bridge_u64(w, &k, word_count);
a1._pad = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i1_devnode = 0; i1_devnode < 128; i1_devnode++) {
a1.devnode[i1_devnode] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_sysname = 0; i1_sysname < 64; i1_sysname++) {
a1.sysname[i1_sysname] = (uint8_t)bridge_u64(w, &k, word_count);
}
    uint64_t r = (uint64_t)(vein_udev_monitor_pop_event(a0, &a1));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.action);
w[ob1 + 1] = (uint64_t)(a1.kind);
w[ob1 + 2] = (uint64_t)(a1.devnum);
w[ob1 + 3] = (uint64_t)(a1.boot_vga);
w[ob1 + 4] = (uint64_t)(a1._pad);
for (size_t i1_devnode = 0; i1_devnode < 128; i1_devnode++) {
w[ob1 + 5 + (int64_t)i1_devnode * 1] = (uint64_t)(a1.devnode[i1_devnode]);
}
for (size_t i1_sysname = 0; i1_sysname < 64; i1_sysname++) {
w[ob1 + 133 + (int64_t)i1_sysname * 1] = (uint64_t)(a1.sysname[i1_sysname]);
}
    }
    return r;
}

static uint64_t bridge_call_vein_input_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_create(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_input_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_input_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_input_get_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_get_fd(a0));
    return r;
}

static uint64_t bridge_call_vein_input_dispatch(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_dispatch(a0));
    return r;
}

static uint64_t bridge_call_vein_input_pop_event(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    VeinRawInputEvent a1; memset(&a1, 0, sizeof a1);
a1.kind = (uint32_t)bridge_u64(w, &k, word_count);
a1.device_id = (uint32_t)bridge_u64(w, &k, word_count);
a1.time_usec = (uint64_t)bridge_u64(w, &k, word_count);
a1.code = (uint32_t)bridge_u64(w, &k, word_count);
a1.state = (uint32_t)bridge_u64(w, &k, word_count);
a1.slot = (int32_t)bridge_u64(w, &k, word_count);
a1._pad = (uint32_t)bridge_u64(w, &k, word_count);
a1.dx = (double)bridge_u64(w, &k, word_count);
a1.dy = (double)bridge_u64(w, &k, word_count);
a1.unaccel_dx = (double)bridge_u64(w, &k, word_count);
a1.unaccel_dy = (double)bridge_u64(w, &k, word_count);
a1.v120_x = (double)bridge_u64(w, &k, word_count);
a1.v120_y = (double)bridge_u64(w, &k, word_count);
a1.tool_serial = (uint64_t)bridge_u64(w, &k, word_count);
a1.tool_id = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_pop_event(a0, &a1));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.kind);
w[ob1 + 1] = (uint64_t)(a1.device_id);
w[ob1 + 2] = (uint64_t)(a1.time_usec);
w[ob1 + 3] = (uint64_t)(a1.code);
w[ob1 + 4] = (uint64_t)(a1.state);
w[ob1 + 5] = (uint64_t)(a1.slot);
w[ob1 + 6] = (uint64_t)(a1._pad);
w[ob1 + 7] = (uint64_t)(a1.dx);
w[ob1 + 8] = (uint64_t)(a1.dy);
w[ob1 + 9] = (uint64_t)(a1.unaccel_dx);
w[ob1 + 10] = (uint64_t)(a1.unaccel_dy);
w[ob1 + 11] = (uint64_t)(a1.v120_x);
w[ob1 + 12] = (uint64_t)(a1.v120_y);
w[ob1 + 13] = (uint64_t)(a1.tool_serial);
w[ob1 + 14] = (uint64_t)(a1.tool_id);
    }
    return r;
}

static uint64_t bridge_call_vein_input_suspend(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_suspend(a0));
    return r;
}

static uint64_t bridge_call_vein_input_resume(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_resume(a0));
    return r;
}

static uint64_t bridge_call_vein_input_device_name(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a3 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_device_name(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_input_device_ids(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_device_ids(a0, a1, &a2, &a3));
    w[o2] = (uint64_t)a2;
    w[o3] = (uint64_t)a3;
    return r;
}

static uint64_t bridge_call_vein_input_device_config_i32(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_device_config_i32(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_input_device_config_f64(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    double a3 = bridge_f64(bridge_u64(w, &k, word_count));
    uint64_t r = (uint64_t)(vein_input_device_config_f64(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_input_device_config_calib_matrix(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_input_device_config_calib_matrix(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xkb_create_rmlvo(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xkb_create_rmlvo(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_xkb_keymap_from_fd_safe(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xkb_keymap_from_fd_safe(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_xkb_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_xkb_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_xkb_feed_key(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    VeinXkbKeyResult a3; memset(&a3, 0, sizeof a3);
a3.keysym = (uint32_t)bridge_u64(w, &k, word_count);
a3.mods_depressed = (uint32_t)bridge_u64(w, &k, word_count);
a3.mods_latched = (uint32_t)bridge_u64(w, &k, word_count);
a3.mods_locked = (uint32_t)bridge_u64(w, &k, word_count);
a3.group = (uint32_t)bridge_u64(w, &k, word_count);
a3.utf8_len = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i3_utf8 = 0; i3_utf8 < 32; i3_utf8++) {
a3.utf8[i3_utf8] = (uint8_t)bridge_u64(w, &k, word_count);
}
    uint64_t r = (uint64_t)(vein_xkb_feed_key(a0, a1, a2, &a3));
    {
        size_t ob3 = o3;
w[ob3 + 0] = (uint64_t)(a3.keysym);
w[ob3 + 1] = (uint64_t)(a3.mods_depressed);
w[ob3 + 2] = (uint64_t)(a3.mods_latched);
w[ob3 + 3] = (uint64_t)(a3.mods_locked);
w[ob3 + 4] = (uint64_t)(a3.group);
w[ob3 + 5] = (uint64_t)(a3.utf8_len);
for (size_t i3_utf8 = 0; i3_utf8 < 32; i3_utf8++) {
w[ob3 + 6 + (int64_t)i3_utf8 * 1] = (uint64_t)(a3.utf8[i3_utf8]);
}
    }
    return r;
}

static uint64_t bridge_call_vein_xkb_get_mods(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o4 = k;
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xkb_get_mods(a0, &a1, &a2, &a3, &a4));
    w[o1] = (uint64_t)a1;
    w[o2] = (uint64_t)a2;
    w[o3] = (uint64_t)a3;
    w[o4] = (uint64_t)a4;
    return r;
}

static uint64_t bridge_call_vein_xkb_export_keymap_memfd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xkb_export_keymap_memfd(a0, &a1));
    bridge_track_fd((int32_t)r);
    w[o1] = (uint64_t)a1;
    return r;
}

static uint64_t bridge_call_vein_xkb_create_test_memfd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a1 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xkb_create_test_memfd(a0, a1, a2));
    bridge_track_fd((int32_t)r);
    return r;
}

static uint64_t bridge_call_vein_drm_open_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_open_fd(a0));
    return r;
}

static uint64_t bridge_call_vein_drm_close(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_drm_close(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_drm_get_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_get_fd(a0));
    return r;
}

static uint64_t bridge_call_vein_drm_snapshot_state(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_snapshot_state(a0));
    return r;
}

static uint64_t bridge_call_vein_drm_restore_state(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_restore_state(a0));
    return r;
}

static uint64_t bridge_call_vein_drm_enum_connectors(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    uint64_t n1 = bridge_u64(w, &k, word_count);
    VeinDrmConnectorInfo *a1 = (VeinDrmConnectorInfo *)calloc(n1 ? (size_t)n1 : 1, sizeof(VeinDrmConnectorInfo));
    if (!a1) abort();
    for (size_t i1 = 0; i1 < (size_t)n1; i1++) {
a1[i1].connector_id = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].connector_type = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].connector_type_id = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].connected = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].crtc_id = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].physical_w_mm = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].physical_h_mm = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].non_desktop = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].mode_count = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].has_hdr_metadata = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].hdr_max_cll = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].hdr_max_fall = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].hdr_min_luma_0001 = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].vrr_capable = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i1_make = 0; i1_make < 32; i1_make++) {
a1[i1].make[i1_make] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_model = 0; i1_model < 32; i1_model++) {
a1[i1].model[i1_model] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_serial = 0; i1_serial < 32; i1_serial++) {
a1[i1].serial[i1_serial] = (uint8_t)bridge_u64(w, &k, word_count);
}
    }
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_enum_connectors(a0, a1, a2));
    for (size_t i1 = 0; i1 < (size_t)n1; i1++) {
        size_t ob1 = o1 + 1 + i1 * 110;
    w[ob1 + 0] = (uint64_t)(a1[i1].connector_id);
    w[ob1 + 1] = (uint64_t)(a1[i1].connector_type);
    w[ob1 + 2] = (uint64_t)(a1[i1].connector_type_id);
    w[ob1 + 3] = (uint64_t)(a1[i1].connected);
    w[ob1 + 4] = (uint64_t)(a1[i1].crtc_id);
    w[ob1 + 5] = (uint64_t)(a1[i1].physical_w_mm);
    w[ob1 + 6] = (uint64_t)(a1[i1].physical_h_mm);
    w[ob1 + 7] = (uint64_t)(a1[i1].non_desktop);
    w[ob1 + 8] = (uint64_t)(a1[i1].mode_count);
    w[ob1 + 9] = (uint64_t)(a1[i1].has_hdr_metadata);
    w[ob1 + 10] = (uint64_t)(a1[i1].hdr_max_cll);
    w[ob1 + 11] = (uint64_t)(a1[i1].hdr_max_fall);
    w[ob1 + 12] = (uint64_t)(a1[i1].hdr_min_luma_0001);
    w[ob1 + 13] = (uint64_t)(a1[i1].vrr_capable);
    for (size_t i1_make = 0; i1_make < 32; i1_make++) {
    w[ob1 + 14 + (int64_t)i1_make * 1] = (uint64_t)(a1[i1].make[i1_make]);
    }
    for (size_t i1_model = 0; i1_model < 32; i1_model++) {
    w[ob1 + 46 + (int64_t)i1_model * 1] = (uint64_t)(a1[i1].model[i1_model]);
    }
    for (size_t i1_serial = 0; i1_serial < 32; i1_serial++) {
    w[ob1 + 78 + (int64_t)i1_serial * 1] = (uint64_t)(a1[i1].serial[i1_serial]);
    }
    }
    free(a1);
    return r;
}

static uint64_t bridge_call_vein_drm_get_connector_modes(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    uint64_t n2 = bridge_u64(w, &k, word_count);
    VeinDrmMode *a2 = (VeinDrmMode *)calloc(n2 ? (size_t)n2 : 1, sizeof(VeinDrmMode));
    if (!a2) abort();
    for (size_t i2 = 0; i2 < (size_t)n2; i2++) {
a2[i2].width = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2].height = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2].refresh_mhz = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2].flags = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2].type = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2].preferred = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2].clock_khz = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2]._pad = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i2_name = 0; i2_name < 32; i2_name++) {
a2[i2].name[i2_name] = (uint8_t)bridge_u64(w, &k, word_count);
}
    }
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_get_connector_modes(a0, a1, a2, a3));
    for (size_t i2 = 0; i2 < (size_t)n2; i2++) {
        size_t ob2 = o2 + 1 + i2 * 40;
    w[ob2 + 0] = (uint64_t)(a2[i2].width);
    w[ob2 + 1] = (uint64_t)(a2[i2].height);
    w[ob2 + 2] = (uint64_t)(a2[i2].refresh_mhz);
    w[ob2 + 3] = (uint64_t)(a2[i2].flags);
    w[ob2 + 4] = (uint64_t)(a2[i2].type);
    w[ob2 + 5] = (uint64_t)(a2[i2].preferred);
    w[ob2 + 6] = (uint64_t)(a2[i2].clock_khz);
    w[ob2 + 7] = (uint64_t)(a2[i2]._pad);
    for (size_t i2_name = 0; i2_name < 32; i2_name++) {
    w[ob2 + 8 + (int64_t)i2_name * 1] = (uint64_t)(a2[i2].name[i2_name]);
    }
    }
    free(a2);
    return r;
}

static uint64_t bridge_call_vein_drm_enum_crtcs(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    uint64_t n1 = bridge_u64(w, &k, word_count);
    VeinDrmCrtcInfo *a1 = (VeinDrmCrtcInfo *)calloc(n1 ? (size_t)n1 : 1, sizeof(VeinDrmCrtcInfo));
    if (!a1) abort();
    for (size_t i1 = 0; i1 < (size_t)n1; i1++) {
a1[i1].crtc_id = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].active = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].mode_valid = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].width = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].height = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].refresh_mhz = (uint32_t)bridge_u64(w, &k, word_count);
    }
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_enum_crtcs(a0, a1, a2));
    for (size_t i1 = 0; i1 < (size_t)n1; i1++) {
        size_t ob1 = o1 + 1 + i1 * 6;
    w[ob1 + 0] = (uint64_t)(a1[i1].crtc_id);
    w[ob1 + 1] = (uint64_t)(a1[i1].active);
    w[ob1 + 2] = (uint64_t)(a1[i1].mode_valid);
    w[ob1 + 3] = (uint64_t)(a1[i1].width);
    w[ob1 + 4] = (uint64_t)(a1[i1].height);
    w[ob1 + 5] = (uint64_t)(a1[i1].refresh_mhz);
    }
    free(a1);
    return r;
}

static uint64_t bridge_call_vein_drm_enum_planes(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    uint64_t n1 = bridge_u64(w, &k, word_count);
    VeinDrmPlaneInfo *a1 = (VeinDrmPlaneInfo *)calloc(n1 ? (size_t)n1 : 1, sizeof(VeinDrmPlaneInfo));
    if (!a1) abort();
    for (size_t i1 = 0; i1 < (size_t)n1; i1++) {
a1[i1].plane_id = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].possible_crtcs = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].plane_type = (uint32_t)bridge_u64(w, &k, word_count);
a1[i1].crtc_id = (uint32_t)bridge_u64(w, &k, word_count);
    }
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_enum_planes(a0, a1, a2));
    for (size_t i1 = 0; i1 < (size_t)n1; i1++) {
        size_t ob1 = o1 + 1 + i1 * 4;
    w[ob1 + 0] = (uint64_t)(a1[i1].plane_id);
    w[ob1 + 1] = (uint64_t)(a1[i1].possible_crtcs);
    w[ob1 + 2] = (uint64_t)(a1[i1].plane_type);
    w[ob1 + 3] = (uint64_t)(a1[i1].crtc_id);
    }
    free(a1);
    return r;
}

static uint64_t bridge_call_vein_drm_enum_plane_formats(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_enum_plane_formats(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_drm_set_vrr(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_set_vrr(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_drm_set_dpms(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_set_dpms(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_drm_set_hdr_metadata(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    uint64_t n3 = bridge_u64(w, &k, word_count);
    VeinHdrStaticMeta *a3 = (VeinHdrStaticMeta *)calloc(n3 ? (size_t)n3 : 1, sizeof(VeinHdrStaticMeta));
    if (!a3) abort();
    for (size_t i3 = 0; i3 < (size_t)n3; i3++) {
a3[i3].eotf = (uint32_t)bridge_u64(w, &k, word_count);
a3[i3].max_cll = (uint32_t)bridge_u64(w, &k, word_count);
a3[i3].max_fall = (uint32_t)bridge_u64(w, &k, word_count);
a3[i3].max_luma = (uint32_t)bridge_u64(w, &k, word_count);
a3[i3].min_luma_0001 = (uint32_t)bridge_u64(w, &k, word_count);
a3[i3]._pad = (uint32_t)bridge_u64(w, &k, word_count);
    }
    uint64_t r = (uint64_t)(vein_drm_set_hdr_metadata(a0, a1, a2, a3));
    for (size_t i3 = 0; i3 < (size_t)n3; i3++) {
        size_t ob3 = o3 + 1 + i3 * 6;
    w[ob3 + 0] = (uint64_t)(a3[i3].eotf);
    w[ob3 + 1] = (uint64_t)(a3[i3].max_cll);
    w[ob3 + 2] = (uint64_t)(a3[i3].max_fall);
    w[ob3 + 3] = (uint64_t)(a3[i3].max_luma);
    w[ob3 + 4] = (uint64_t)(a3[i3].min_luma_0001);
    w[ob3 + 5] = (uint64_t)(a3[i3]._pad);
    }
    free(a3);
    return r;
}

static uint64_t bridge_call_vein_drm_set_gamma_lut(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_set_gamma_lut(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_drm_set_ctm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_set_ctm(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_drm_atomic_modeset_commit(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a8 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_atomic_modeset_commit(a0, a1, a2, a3, a4, a5, a6, a7, a8));
    return r;
}

static uint64_t bridge_call_vein_drm_handle_events(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_handle_events(a0));
    return r;
}

static uint64_t bridge_call_vein_drm_pop_flip_event(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    VeinDrmFlipEvent a1; memset(&a1, 0, sizeof a1);
a1.crtc_id = (uint32_t)bridge_u64(w, &k, word_count);
a1.frame = (uint32_t)bridge_u64(w, &k, word_count);
a1.sec = (uint32_t)bridge_u64(w, &k, word_count);
a1.usec = (uint32_t)bridge_u64(w, &k, word_count);
a1.user_data = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_pop_flip_event(a0, &a1));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.crtc_id);
w[ob1 + 1] = (uint64_t)(a1.frame);
w[ob1 + 2] = (uint64_t)(a1.sec);
w[ob1 + 3] = (uint64_t)(a1.usec);
w[ob1 + 4] = (uint64_t)(a1.user_data);
    }
    return r;
}

static uint64_t bridge_call_vein_drm_create_lease(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_create_lease(a0, a1, a2, &a3));
    bridge_track_fd((int32_t)r);
    w[o3] = (uint64_t)a3;
    return r;
}

static uint64_t bridge_call_vein_drm_revoke_lease(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_revoke_lease(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_drm_drop_master_safe(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_drop_master_safe(a0));
    return r;
}

static uint64_t bridge_call_vein_drm_present_dumb(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_present_dumb(a0, a1, a2, a3, a4, a5, a6, a7));
    return r;
}

static uint64_t bridge_call_vein_drm_present_dumb_region(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a8 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a9 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a10 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a11 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_present_dumb_region(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11));
    return r;
}

static uint64_t bridge_call_vein_drm_move_cursor(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_move_cursor(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_drm_set_cursor_image(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_set_cursor_image(a0, a1, a2, a3, a4, a5, a6));
    return r;
}

static uint64_t bridge_call_vein_drm_get_gamma_size(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_get_gamma_size(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_drm_device_rdev(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_device_rdev(a0));
    return r;
}

static uint64_t bridge_call_vein_drm_add_fb_from_dmabuf(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a6 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_add_fb_from_dmabuf(a0, a1, a2, a3, a4, a5, a6, a7));
    return r;
}

static uint64_t bridge_call_vein_drm_add_fb_from_dmabuf_planes(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a5 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a7 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a8 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_add_fb_from_dmabuf_planes(a0, a1, a2, a3, a4, a5, a6, a7, a8));
    return r;
}

static uint64_t bridge_call_vein_drm_rm_fb(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    vein_drm_rm_fb(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_drm_present_fb(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_present_fb(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_drm_try_page_flip(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_try_page_flip(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_drm_try_page_flip_ex(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_try_page_flip_ex(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_drm_has_async_page_flip(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_has_async_page_flip(a0));
    return r;
}

static uint64_t bridge_call_vein_drm_has_syncobj_timeline(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_has_syncobj_timeline(a0));
    return r;
}

static uint64_t bridge_call_vein_drm_syncobj_import(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_syncobj_import(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_drm_syncobj_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    vein_drm_syncobj_destroy(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_drm_syncobj_wait(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    int64_t a3 = (int64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_syncobj_wait(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_drm_syncobj_wait_poll(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_syncobj_wait_poll(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_drm_syncobj_export_eventfd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_syncobj_export_eventfd(a0, a1, a2));
    bridge_track_fd((int32_t)r);
    return r;
}

static uint64_t bridge_call_vein_drm_syncobj_signal(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_drm_syncobj_signal(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_drm_parse_edid(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a1 = (size_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    VeinDrmConnectorInfo a2; memset(&a2, 0, sizeof a2);
a2.connector_id = (uint32_t)bridge_u64(w, &k, word_count);
a2.connector_type = (uint32_t)bridge_u64(w, &k, word_count);
a2.connector_type_id = (uint32_t)bridge_u64(w, &k, word_count);
a2.connected = (uint32_t)bridge_u64(w, &k, word_count);
a2.crtc_id = (uint32_t)bridge_u64(w, &k, word_count);
a2.physical_w_mm = (uint32_t)bridge_u64(w, &k, word_count);
a2.physical_h_mm = (uint32_t)bridge_u64(w, &k, word_count);
a2.non_desktop = (uint32_t)bridge_u64(w, &k, word_count);
a2.mode_count = (uint32_t)bridge_u64(w, &k, word_count);
a2.has_hdr_metadata = (uint32_t)bridge_u64(w, &k, word_count);
a2.hdr_max_cll = (uint32_t)bridge_u64(w, &k, word_count);
a2.hdr_max_fall = (uint32_t)bridge_u64(w, &k, word_count);
a2.hdr_min_luma_0001 = (uint32_t)bridge_u64(w, &k, word_count);
a2.vrr_capable = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i2_make = 0; i2_make < 32; i2_make++) {
a2.make[i2_make] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i2_model = 0; i2_model < 32; i2_model++) {
a2.model[i2_model] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i2_serial = 0; i2_serial < 32; i2_serial++) {
a2.serial[i2_serial] = (uint8_t)bridge_u64(w, &k, word_count);
}
    uint64_t r = (uint64_t)(vein_drm_parse_edid(a0, a1, &a2));
    {
        size_t ob2 = o2;
w[ob2 + 0] = (uint64_t)(a2.connector_id);
w[ob2 + 1] = (uint64_t)(a2.connector_type);
w[ob2 + 2] = (uint64_t)(a2.connector_type_id);
w[ob2 + 3] = (uint64_t)(a2.connected);
w[ob2 + 4] = (uint64_t)(a2.crtc_id);
w[ob2 + 5] = (uint64_t)(a2.physical_w_mm);
w[ob2 + 6] = (uint64_t)(a2.physical_h_mm);
w[ob2 + 7] = (uint64_t)(a2.non_desktop);
w[ob2 + 8] = (uint64_t)(a2.mode_count);
w[ob2 + 9] = (uint64_t)(a2.has_hdr_metadata);
w[ob2 + 10] = (uint64_t)(a2.hdr_max_cll);
w[ob2 + 11] = (uint64_t)(a2.hdr_max_fall);
w[ob2 + 12] = (uint64_t)(a2.hdr_min_luma_0001);
w[ob2 + 13] = (uint64_t)(a2.vrr_capable);
for (size_t i2_make = 0; i2_make < 32; i2_make++) {
w[ob2 + 14 + (int64_t)i2_make * 1] = (uint64_t)(a2.make[i2_make]);
}
for (size_t i2_model = 0; i2_model < 32; i2_model++) {
w[ob2 + 46 + (int64_t)i2_model * 1] = (uint64_t)(a2.model[i2_model]);
}
for (size_t i2_serial = 0; i2_serial < 32; i2_serial++) {
w[ob2 + 78 + (int64_t)i2_serial * 1] = (uint64_t)(a2.serial[i2_serial]);
}
    }
    return r;
}

static uint64_t bridge_call_vein_gbm_create_device(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gbm_create_device(a0));
    return r;
}

static uint64_t bridge_call_vein_gbm_destroy_device(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_gbm_destroy_device(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_gbm_bo_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o7 = k;
    VeinGbmExport a7; memset(&a7, 0, sizeof a7);
a7.bo_handle = (uint64_t)bridge_u64(w, &k, word_count);
a7.width = (uint32_t)bridge_u64(w, &k, word_count);
a7.height = (uint32_t)bridge_u64(w, &k, word_count);
a7.format = (uint32_t)bridge_u64(w, &k, word_count);
a7.num_planes = (uint32_t)bridge_u64(w, &k, word_count);
a7.modifier = (uint64_t)bridge_u64(w, &k, word_count);
for (size_t i7_fds = 0; i7_fds < 4; i7_fds++) {
a7.fds[i7_fds] = (int32_t)bridge_u64(w, &k, word_count);
}
for (size_t i7_strides = 0; i7_strides < 4; i7_strides++) {
a7.strides[i7_strides] = (uint32_t)bridge_u64(w, &k, word_count);
}
for (size_t i7_offsets = 0; i7_offsets < 4; i7_offsets++) {
a7.offsets[i7_offsets] = (uint32_t)bridge_u64(w, &k, word_count);
}
    uint64_t r = (uint64_t)(vein_gbm_bo_create(a0, a1, a2, a3, a4, a5, a6, &a7));
    {
        size_t ob7 = o7;
w[ob7 + 0] = (uint64_t)(a7.bo_handle);
w[ob7 + 1] = (uint64_t)(a7.width);
w[ob7 + 2] = (uint64_t)(a7.height);
w[ob7 + 3] = (uint64_t)(a7.format);
w[ob7 + 4] = (uint64_t)(a7.num_planes);
w[ob7 + 5] = (uint64_t)(a7.modifier);
for (size_t i7_fds = 0; i7_fds < 4; i7_fds++) {
w[ob7 + 6 + (int64_t)i7_fds * 1] = (uint64_t)(a7.fds[i7_fds]);
}
for (size_t i7_strides = 0; i7_strides < 4; i7_strides++) {
w[ob7 + 10 + (int64_t)i7_strides * 1] = (uint64_t)(a7.strides[i7_strides]);
}
for (size_t i7_offsets = 0; i7_offsets < 4; i7_offsets++) {
w[ob7 + 14 + (int64_t)i7_offsets * 1] = (uint64_t)(a7.offsets[i7_offsets]);
}
    }
    return r;
}

static uint64_t bridge_call_vein_gbm_bo_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_gbm_bo_destroy(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_gles_create_surfaceless(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(vein_gles_create_surfaceless());
    return r;
}

static uint64_t bridge_call_vein_gles_create_gbm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_create_gbm(a0));
    return r;
}

static uint64_t bridge_call_vein_gles_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_gles_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_gles_make_current(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_make_current(a0));
    return r;
}

static uint64_t bridge_call_vein_gles_is_gles3(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_is_gles3(a0));
    return r;
}

static uint64_t bridge_call_vein_gles_background_effects_available(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_background_effects_available(a0));
    return r;
}

static uint64_t bridge_call_vein_gles_create_fbo(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_create_fbo(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_gles_create_scanout_fbo(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o4 = k;
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o5 = k;
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o6 = k;
    uint64_t a6 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_create_scanout_fbo(a0, a1, a2, a3, &a4, &a5, &a6));
    bridge_track_fd(a4);
    w[o4] = (uint64_t)a4;
    w[o5] = (uint64_t)a5;
    w[o6] = (uint64_t)a6;
    return r;
}

static uint64_t bridge_call_vein_gles_destroy_fbo(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_gles_destroy_fbo(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_gles_bind_fbo(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_bind_fbo(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_gles_finish(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_gles_finish(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_gles_query_dmabuf_formats(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_query_dmabuf_formats(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_gles_upload_shm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_upload_shm(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_vein_gles_update_shm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_update_shm(a0, a1, a2, a3, a4, a5, a6));
    return r;
}

static uint64_t bridge_call_vein_gles_import_dmabuf(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    VeinGlesDmabuf a1; memset(&a1, 0, sizeof a1);
a1.width = (uint32_t)bridge_u64(w, &k, word_count);
a1.height = (uint32_t)bridge_u64(w, &k, word_count);
a1.fourcc = (uint32_t)bridge_u64(w, &k, word_count);
a1.num_planes = (uint32_t)bridge_u64(w, &k, word_count);
a1.flags = (uint32_t)bridge_u64(w, &k, word_count);
a1._pad = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i1_fds = 0; i1_fds < 4; i1_fds++) {
a1.fds[i1_fds] = (int32_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_offsets = 0; i1_offsets < 4; i1_offsets++) {
a1.offsets[i1_offsets] = (uint32_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_strides = 0; i1_strides < 4; i1_strides++) {
a1.strides[i1_strides] = (uint32_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_modifiers = 0; i1_modifiers < 4; i1_modifiers++) {
a1.modifiers[i1_modifiers] = (uint64_t)bridge_u64(w, &k, word_count);
}
    uint64_t r = (uint64_t)(vein_gles_import_dmabuf(a0, &a1));
    return r;
}

static uint64_t bridge_call_vein_gles_destroy_texture(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_gles_destroy_texture(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_gles_clear(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    float a1 = bridge_f32(bridge_u64(w, &k, word_count));
    float a2 = bridge_f32(bridge_u64(w, &k, word_count));
    float a3 = bridge_f32(bridge_u64(w, &k, word_count));
    float a4 = bridge_f32(bridge_u64(w, &k, word_count));
    vein_gles_clear(a0, a1, a2, a3, a4);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_gles_set_scissor(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    vein_gles_set_scissor(a0, a1, a2, a3, a4, a5);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_gles_disable_scissor(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_gles_disable_scissor(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_gles_draw_solid(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    float a1 = bridge_f32(bridge_u64(w, &k, word_count));
    float a2 = bridge_f32(bridge_u64(w, &k, word_count));
    float a3 = bridge_f32(bridge_u64(w, &k, word_count));
    float a4 = bridge_f32(bridge_u64(w, &k, word_count));
    float a5 = bridge_f32(bridge_u64(w, &k, word_count));
    float a6 = bridge_f32(bridge_u64(w, &k, word_count));
    float a7 = bridge_f32(bridge_u64(w, &k, word_count));
    float a8 = bridge_f32(bridge_u64(w, &k, word_count));
    float a9 = bridge_f32(bridge_u64(w, &k, word_count));
    float a10 = bridge_f32(bridge_u64(w, &k, word_count));
    float a11 = bridge_f32(bridge_u64(w, &k, word_count));
    float a12 = bridge_f32(bridge_u64(w, &k, word_count));
    float a13 = bridge_f32(bridge_u64(w, &k, word_count));
    int32_t a14 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a15 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_draw_solid(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15));
    return r;
}

static uint64_t bridge_call_vein_gles_draw_texture(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    float a2 = bridge_f32(bridge_u64(w, &k, word_count));
    float a3 = bridge_f32(bridge_u64(w, &k, word_count));
    float a4 = bridge_f32(bridge_u64(w, &k, word_count));
    float a5 = bridge_f32(bridge_u64(w, &k, word_count));
    float a6 = bridge_f32(bridge_u64(w, &k, word_count));
    float a7 = bridge_f32(bridge_u64(w, &k, word_count));
    float a8 = bridge_f32(bridge_u64(w, &k, word_count));
    float a9 = bridge_f32(bridge_u64(w, &k, word_count));
    float a10 = bridge_f32(bridge_u64(w, &k, word_count));
    float a11 = bridge_f32(bridge_u64(w, &k, word_count));
    float a12 = bridge_f32(bridge_u64(w, &k, word_count));
    float a13 = bridge_f32(bridge_u64(w, &k, word_count));
    float a14 = bridge_f32(bridge_u64(w, &k, word_count));
    uint32_t a15 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a16 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a17 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a18 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_draw_texture(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18));
    return r;
}

static uint64_t bridge_call_vein_gles_blur_region(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    float a2 = bridge_f32(bridge_u64(w, &k, word_count));
    float a3 = bridge_f32(bridge_u64(w, &k, word_count));
    float a4 = bridge_f32(bridge_u64(w, &k, word_count));
    float a5 = bridge_f32(bridge_u64(w, &k, word_count));
    float a6 = bridge_f32(bridge_u64(w, &k, word_count));
    float a7 = bridge_f32(bridge_u64(w, &k, word_count));
    float a8 = bridge_f32(bridge_u64(w, &k, word_count));
    float a9 = bridge_f32(bridge_u64(w, &k, word_count));
    float a10 = bridge_f32(bridge_u64(w, &k, word_count));
    float a11 = bridge_f32(bridge_u64(w, &k, word_count));
    int32_t a12 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a13 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_blur_region(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13));
    return r;
}

static uint64_t bridge_call_vein_gles_read_pixels(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a7 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_read_pixels(a0, a1, a2, a3, a4, a5, a6, a7));
    return r;
}

static uint64_t bridge_call_vein_gles_export_dmabuf(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o4 = k;
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o5 = k;
    uint64_t a5 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_gles_export_dmabuf(a0, a1, &a2, &a3, &a4, &a5));
    bridge_track_fd(a2);
    w[o2] = (uint64_t)a2;
    w[o3] = (uint64_t)a3;
    w[o4] = (uint64_t)a4;
    w[o5] = (uint64_t)a5;
    return r;
}

static uint64_t bridge_call_vein_vk_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_create(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_vk_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_vk_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_vk_has_dmabuf_import(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_has_dmabuf_import(a0));
    return r;
}

static uint64_t bridge_call_vein_vk_has_ycbcr(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_has_ycbcr(a0));
    return r;
}

static uint64_t bridge_call_vein_vk_has_external_semaphore(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_has_external_semaphore(a0));
    return r;
}

static uint64_t bridge_call_vein_vk_device_name(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_device_name(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_vk_create_target(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_create_target(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_vk_create_scanout_target(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o5 = k;
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o6 = k;
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o7 = k;
    uint64_t a7 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_create_scanout_target(a0, a1, a2, a3, a4, &a5, &a6, &a7));
    bridge_track_fd(a5);
    w[o5] = (uint64_t)a5;
    w[o6] = (uint64_t)a6;
    w[o7] = (uint64_t)a7;
    return r;
}

static uint64_t bridge_call_vein_vk_destroy_target(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_vk_destroy_target(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_vk_query_dmabuf_formats(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_query_dmabuf_formats(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_vk_upload_shm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_upload_shm(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_vein_vk_update_shm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_update_shm(a0, a1, a2, a3, a4, a5, a6));
    return r;
}

static uint64_t bridge_call_vein_vk_import_dmabuf(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    VeinVkDmabuf a1; memset(&a1, 0, sizeof a1);
a1.width = (uint32_t)bridge_u64(w, &k, word_count);
a1.height = (uint32_t)bridge_u64(w, &k, word_count);
a1.fourcc = (uint32_t)bridge_u64(w, &k, word_count);
a1.num_planes = (uint32_t)bridge_u64(w, &k, word_count);
a1.ycbcr_matrix = (uint32_t)bridge_u64(w, &k, word_count);
a1.ycbcr_range = (uint32_t)bridge_u64(w, &k, word_count);
a1.ycbcr_siting = (uint32_t)bridge_u64(w, &k, word_count);
a1._pad = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i1_fds = 0; i1_fds < 4; i1_fds++) {
a1.fds[i1_fds] = (int32_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_offsets = 0; i1_offsets < 4; i1_offsets++) {
a1.offsets[i1_offsets] = (uint32_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_strides = 0; i1_strides < 4; i1_strides++) {
a1.strides[i1_strides] = (uint32_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_modifiers = 0; i1_modifiers < 4; i1_modifiers++) {
a1.modifiers[i1_modifiers] = (uint64_t)bridge_u64(w, &k, word_count);
}
    uint64_t r = (uint64_t)(vein_vk_import_dmabuf(a0, &a1));
    return r;
}

static uint64_t bridge_call_vein_vk_destroy_texture(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_vk_destroy_texture(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_vk_upload_lut(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a3 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_upload_lut(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_vk_clear_lut(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_vk_clear_lut(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_vk_has_lut(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_has_lut(a0));
    return r;
}

static uint64_t bridge_call_vein_vk_begin_frame(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    float a2 = bridge_f32(bridge_u64(w, &k, word_count));
    float a3 = bridge_f32(bridge_u64(w, &k, word_count));
    float a4 = bridge_f32(bridge_u64(w, &k, word_count));
    float a5 = bridge_f32(bridge_u64(w, &k, word_count));
    uint64_t r = (uint64_t)(vein_vk_begin_frame(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_vein_vk_draw_solid(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    VeinVkPush a1; memset(&a1, 0, sizeof a1);
for (size_t i1_pos_a = 0; i1_pos_a < 4; i1_pos_a++) {
a1.pos_a[i1_pos_a] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i1_pos_b = 0; i1_pos_b < 4; i1_pos_b++) {
a1.pos_b[i1_pos_b] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i1_tex_a = 0; i1_tex_a < 4; i1_tex_a++) {
a1.tex_a[i1_tex_a] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i1_color = 0; i1_color < 4; i1_color++) {
a1.color[i1_color] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i1_misc = 0; i1_misc < 4; i1_misc++) {
a1.misc[i1_misc] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i1_csc0 = 0; i1_csc0 < 4; i1_csc0++) {
a1.csc0[i1_csc0] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i1_csc1 = 0; i1_csc1 < 4; i1_csc1++) {
a1.csc1[i1_csc1] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i1_csc2 = 0; i1_csc2 < 4; i1_csc2++) {
a1.csc2[i1_csc2] = (float)bridge_u64(w, &k, word_count);
}
    uint64_t r = (uint64_t)(vein_vk_draw_solid(a0, &a1));
    return r;
}

static uint64_t bridge_call_vein_vk_draw_texture(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    VeinVkPush a2; memset(&a2, 0, sizeof a2);
for (size_t i2_pos_a = 0; i2_pos_a < 4; i2_pos_a++) {
a2.pos_a[i2_pos_a] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i2_pos_b = 0; i2_pos_b < 4; i2_pos_b++) {
a2.pos_b[i2_pos_b] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i2_tex_a = 0; i2_tex_a < 4; i2_tex_a++) {
a2.tex_a[i2_tex_a] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i2_color = 0; i2_color < 4; i2_color++) {
a2.color[i2_color] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i2_misc = 0; i2_misc < 4; i2_misc++) {
a2.misc[i2_misc] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i2_csc0 = 0; i2_csc0 < 4; i2_csc0++) {
a2.csc0[i2_csc0] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i2_csc1 = 0; i2_csc1 < 4; i2_csc1++) {
a2.csc1[i2_csc1] = (float)bridge_u64(w, &k, word_count);
}
for (size_t i2_csc2 = 0; i2_csc2 < 4; i2_csc2++) {
a2.csc2[i2_csc2] = (float)bridge_u64(w, &k, word_count);
}
    uint64_t r = (uint64_t)(vein_vk_draw_texture(a0, a1, &a2));
    return r;
}

static uint64_t bridge_call_vein_vk_capture_and_blur(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    float a2 = bridge_f32(bridge_u64(w, &k, word_count));
    float a3 = bridge_f32(bridge_u64(w, &k, word_count));
    float a4 = bridge_f32(bridge_u64(w, &k, word_count));
    float a5 = bridge_f32(bridge_u64(w, &k, word_count));
    float a6 = bridge_f32(bridge_u64(w, &k, word_count));
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a8 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_capture_and_blur(a0, a1, a2, a3, a4, a5, a6, a7, a8));
    return r;
}

static uint64_t bridge_call_vein_vk_end_frame(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_end_frame(a0, a1, a2, &a3));
    bridge_track_fd(a3);
    w[o3] = (uint64_t)a3;
    return r;
}

static uint64_t bridge_call_vein_vk_end_frame_nosync(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_end_frame_nosync(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_vk_read_pixels(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a7 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_read_pixels(a0, a1, a2, a3, a4, a5, a6, a7));
    return r;
}

static uint64_t bridge_call_vein_vk_read_pixels_bgra(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a7 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_vk_read_pixels_bgra(a0, a1, a2, a3, a4, a5, a6, a7));
    return r;
}

static uint64_t bridge_call_vein_nested_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_nested_create(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_nested_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_nested_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_nested_get_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_nested_get_fd(a0));
    return r;
}

static uint64_t bridge_call_vein_nested_dispatch(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_nested_dispatch(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_nested_pop_event(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    VeinNestedEvent a1; memset(&a1, 0, sizeof a1);
a1.kind = (uint32_t)bridge_u64(w, &k, word_count);
a1.time_ms = (uint32_t)bridge_u64(w, &k, word_count);
a1.width = (int32_t)bridge_u64(w, &k, word_count);
a1.height = (int32_t)bridge_u64(w, &k, word_count);
a1.key = (uint32_t)bridge_u64(w, &k, word_count);
a1.state = (uint32_t)bridge_u64(w, &k, word_count);
a1.mods_depressed = (uint32_t)bridge_u64(w, &k, word_count);
a1.mods_latched = (uint32_t)bridge_u64(w, &k, word_count);
a1.mods_locked = (uint32_t)bridge_u64(w, &k, word_count);
a1.mods_group = (uint32_t)bridge_u64(w, &k, word_count);
a1.x = (double)bridge_u64(w, &k, word_count);
a1.y = (double)bridge_u64(w, &k, word_count);
a1.button = (uint32_t)bridge_u64(w, &k, word_count);
a1.axis = (uint32_t)bridge_u64(w, &k, word_count);
a1.value = (double)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_nested_pop_event(a0, &a1));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.kind);
w[ob1 + 1] = (uint64_t)(a1.time_ms);
w[ob1 + 2] = (uint64_t)(a1.width);
w[ob1 + 3] = (uint64_t)(a1.height);
w[ob1 + 4] = (uint64_t)(a1.key);
w[ob1 + 5] = (uint64_t)(a1.state);
w[ob1 + 6] = (uint64_t)(a1.mods_depressed);
w[ob1 + 7] = (uint64_t)(a1.mods_latched);
w[ob1 + 8] = (uint64_t)(a1.mods_locked);
w[ob1 + 9] = (uint64_t)(a1.mods_group);
w[ob1 + 10] = (uint64_t)(a1.x);
w[ob1 + 11] = (uint64_t)(a1.y);
w[ob1 + 12] = (uint64_t)(a1.button);
w[ob1 + 13] = (uint64_t)(a1.axis);
w[ob1 + 14] = (uint64_t)(a1.value);
    }
    return r;
}

static uint64_t bridge_call_vein_nested_present_shm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_nested_present_shm(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_nested_set_title(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    vein_nested_set_title(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_nested_shortcuts_inhibited(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_nested_shortcuts_inhibited(a0));
    return r;
}

static uint64_t bridge_call_vein_loop_clock_monotonic_ns(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(vein_loop_clock_monotonic_ns());
    return r;
}

static uint64_t bridge_call_vein_loop_epoll_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(vein_loop_epoll_create());
    bridge_track_fd((int32_t)r);
    return r;
}

static uint64_t bridge_call_vein_loop_epoll_add(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a3 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_epoll_add(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_loop_epoll_mod(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a3 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_epoll_mod(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_loop_epoll_del(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_epoll_del(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_loop_epoll_close(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    bridge_forget_fd(a0);
    vein_loop_epoll_close(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_loop_close_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    bridge_forget_fd(a0);
    vein_loop_close_fd(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_loop_timer_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(vein_loop_timer_create());
    bridge_track_fd((int32_t)r);
    return r;
}

static uint64_t bridge_call_vein_loop_timer_set(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_timer_set(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_loop_timer_disarm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_timer_disarm(a0));
    return r;
}

static uint64_t bridge_call_vein_loop_timer_read(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_timer_read(a0));
    return r;
}

static uint64_t bridge_call_vein_loop_signal_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint32_t a0 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_signal_create(a0));
    bridge_track_fd((int32_t)r);
    return r;
}

static uint64_t bridge_call_vein_loop_signal_read(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_signal_read(a0));
    return r;
}

static uint64_t bridge_call_vein_loop_waker_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(vein_loop_waker_create());
    bridge_track_fd((int32_t)r);
    return r;
}

static uint64_t bridge_call_vein_loop_waker_wake(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_waker_wake(a0));
    return r;
}

static uint64_t bridge_call_vein_loop_waker_drain(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_waker_drain(a0));
    return r;
}

static uint64_t bridge_call_vein_loop_poll(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    uint64_t n2 = bridge_u64(w, &k, word_count);
    VeinRawLoopEvent *a2 = (VeinRawLoopEvent *)calloc(n2 ? (size_t)n2 : 1, sizeof(VeinRawLoopEvent));
    if (!a2) abort();
    for (size_t i2 = 0; i2 < (size_t)n2; i2++) {
a2[i2].token = (uint64_t)bridge_u64(w, &k, word_count);
a2[i2].kind = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2].fd = (int32_t)bridge_u64(w, &k, word_count);
a2[i2].events_mask = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2]._pad = (uint32_t)bridge_u64(w, &k, word_count);
a2[i2].timer_expirations = (uint64_t)bridge_u64(w, &k, word_count);
a2[i2].signal_no = (int32_t)bridge_u64(w, &k, word_count);
a2[i2]._pad2 = (int32_t)bridge_u64(w, &k, word_count);
    }
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_poll(a0, a1, a2, a3, a4, a5, a6));
    for (size_t i2 = 0; i2 < (size_t)n2; i2++) {
        size_t ob2 = o2 + 1 + i2 * 8;
    w[ob2 + 0] = (uint64_t)(a2[i2].token);
    w[ob2 + 1] = (uint64_t)(a2[i2].kind);
    w[ob2 + 2] = (uint64_t)(a2[i2].fd);
    w[ob2 + 3] = (uint64_t)(a2[i2].events_mask);
    w[ob2 + 4] = (uint64_t)(a2[i2]._pad);
    w[ob2 + 5] = (uint64_t)(a2[i2].timer_expirations);
    w[ob2 + 6] = (uint64_t)(a2[i2].signal_no);
    w[ob2 + 7] = (uint64_t)(a2[i2]._pad2);
    }
    free(a2);
    return r;
}

static uint64_t bridge_call_vein_loop_test_memfd_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_test_memfd_create(a0, a1));
    bridge_track_fd((int32_t)r);
    return r;
}

static uint64_t bridge_call_vein_loop_test_memfd_truncate(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_test_memfd_truncate(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_loop_test_memfd_write(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a3 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_test_memfd_write(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_loop_test_memfd_close(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    bridge_forget_fd(a0);
    vein_loop_test_memfd_close(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_loop_test_socketpair(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    size_t o0 = k;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_test_socketpair(&a0, &a1));
    bridge_track_fd(a0);
    bridge_track_fd(a1);
    w[o0] = (uint64_t)a0;
    w[o1] = (uint64_t)a1;
    return r;
}

static uint64_t bridge_call_vein_loop_test_shm_client_hello(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_test_shm_client_hello(a0));
    return r;
}

static uint64_t bridge_call_vein_loop_test_shm_client_attach(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_loop_test_shm_client_attach(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_vein_xw_probe_ei_portal(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(vein_xw_probe_ei_portal());
    return r;
}

static uint64_t bridge_call_vein_xw_socketpair(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    size_t o0 = k;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_socketpair(&a0, &a1));
    bridge_track_fd(a0);
    bridge_track_fd(a1);
    w[o0] = (uint64_t)a0;
    w[o1] = (uint64_t)a1;
    return r;
}

static uint64_t bridge_call_vein_xw_pipe(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    size_t o0 = k;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_pipe(&a0, &a1));
    bridge_track_fd(a0);
    bridge_track_fd(a1);
    w[o0] = (uint64_t)a0;
    w[o1] = (uint64_t)a1;
    return r;
}

static uint64_t bridge_call_vein_xw_spawn(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    void *a7 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t o8 = k;
    int32_t a8 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_spawn(a0, a1, a2, a3, a4, a5, a6, a7, &a8));
    w[o8] = (uint64_t)a8;
    return r;
}

static uint64_t bridge_call_vein_xw_read_display_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a3 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_read_display_fd(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_xw_waitpid(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_waitpid(a0, a1, &a2));
    w[o2] = (uint64_t)a2;
    return r;
}

static uint64_t bridge_call_vein_xw_kill(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_kill(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_xw_sleep_ms(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    vein_xw_sleep_ms(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_xw_close_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    bridge_forget_fd(a0);
    vein_xw_close_fd(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_connect(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    bridge_forget_fd(a0);
    uint64_t r = (uint64_t)(vein_xw_wm_connect(a0));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_disconnect(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    vein_xw_wm_disconnect(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_fd(a0));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_root(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_root(a0));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_window(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_window(a0));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_atom(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_atom(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_poll_event(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    VeinX11Event a1; memset(&a1, 0, sizeof a1);
a1.kind = (uint32_t)bridge_u64(w, &k, word_count);
a1.window = (uint32_t)bridge_u64(w, &k, word_count);
a1.parent = (uint32_t)bridge_u64(w, &k, word_count);
a1.atom = (uint32_t)bridge_u64(w, &k, word_count);
a1.target = (uint32_t)bridge_u64(w, &k, word_count);
a1.x = (int32_t)bridge_u64(w, &k, word_count);
a1.y = (int32_t)bridge_u64(w, &k, word_count);
a1.width = (int32_t)bridge_u64(w, &k, word_count);
a1.height = (int32_t)bridge_u64(w, &k, word_count);
a1.value_mask = (uint32_t)bridge_u64(w, &k, word_count);
a1.override_redirect = (uint32_t)bridge_u64(w, &k, word_count);
a1.data0 = (uint32_t)bridge_u64(w, &k, word_count);
a1.data1 = (uint32_t)bridge_u64(w, &k, word_count);
a1.data2 = (uint32_t)bridge_u64(w, &k, word_count);
a1.data3 = (uint32_t)bridge_u64(w, &k, word_count);
a1.data4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_poll_event(a0, &a1));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.kind);
w[ob1 + 1] = (uint64_t)(a1.window);
w[ob1 + 2] = (uint64_t)(a1.parent);
w[ob1 + 3] = (uint64_t)(a1.atom);
w[ob1 + 4] = (uint64_t)(a1.target);
w[ob1 + 5] = (uint64_t)(a1.x);
w[ob1 + 6] = (uint64_t)(a1.y);
w[ob1 + 7] = (uint64_t)(a1.width);
w[ob1 + 8] = (uint64_t)(a1.height);
w[ob1 + 9] = (uint64_t)(a1.value_mask);
w[ob1 + 10] = (uint64_t)(a1.override_redirect);
w[ob1 + 11] = (uint64_t)(a1.data0);
w[ob1 + 12] = (uint64_t)(a1.data1);
w[ob1 + 13] = (uint64_t)(a1.data2);
w[ob1 + 14] = (uint64_t)(a1.data3);
w[ob1 + 15] = (uint64_t)(a1.data4);
    }
    return r;
}

static uint64_t bridge_call_vein_xw_wm_flush(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_flush(a0));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_map_window(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_map_window(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_unmap_window(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_unmap_window(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_configure_window(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_configure_window(a0, a1, a2, a3, a4, a5, a6));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_set_focus(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_set_focus(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_send_delete(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_send_delete(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_grab_keyboard(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_grab_keyboard(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_ungrab_keyboard(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_ungrab_keyboard(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_property_u32(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_property_u32(a0, a1, a2, &a3));
    w[o3] = (uint64_t)a3;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_property_u64(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    uint64_t a3 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_property_u64(a0, a1, a2, &a3));
    w[o3] = (uint64_t)a3;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_property_text(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a4 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_property_text(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_window_attrs(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o4 = k;
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o5 = k;
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o6 = k;
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_window_attrs(a0, a1, &a2, &a3, &a4, &a5, &a6));
    w[o2] = (uint64_t)a2;
    w[o3] = (uint64_t)a3;
    w[o4] = (uint64_t)a4;
    w[o5] = (uint64_t)a5;
    w[o6] = (uint64_t)a6;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_set_net_wm_state(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_set_net_wm_state(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_set_xsettings(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_set_xsettings(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_set_selection_owner(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_set_selection_owner(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_clear_selection_owner(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_clear_selection_owner(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_selection_owner(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_selection_owner(a0, a1, &a2));
    w[o2] = (uint64_t)a2;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_convert_selection(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_convert_selection(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_change_property_bytes(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a5 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_change_property_bytes(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_change_property_atoms(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a4 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_change_property_atoms(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_change_property_u32(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_change_property_u32(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_delete_property(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_delete_property(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_property_bytes(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o4 = k;
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o5 = k;
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o6 = k;
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a7 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a8 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_property_bytes(a0, a1, a2, a3, &a4, &a5, &a6, a7, a8));
    w[o4] = (uint64_t)a4;
    w[o5] = (uint64_t)a5;
    w[o6] = (uint64_t)a6;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_property_atoms(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a4 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_property_atoms(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_send_selection_notify(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_send_selection_notify(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_select_window_events(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_select_window_events(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_wm_class(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a3 = (size_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a5 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_wm_class(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_size_hints(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o4 = k;
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o5 = k;
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o6 = k;
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_size_hints(a0, a1, &a2, &a3, &a4, &a5, &a6));
    w[o2] = (uint64_t)a2;
    w[o3] = (uint64_t)a3;
    w[o4] = (uint64_t)a4;
    w[o5] = (uint64_t)a5;
    w[o6] = (uint64_t)a6;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_transient_for(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_transient_for(a0, a1, &a2));
    w[o2] = (uint64_t)a2;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_net_wm_state(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_net_wm_state(a0, a1, &a2));
    w[o2] = (uint64_t)a2;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_window_type_floating(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_window_type_floating(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_get_fullscreen_monitors(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o2 = k;
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o4 = k;
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o5 = k;
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_get_fullscreen_monitors(a0, a1, &a2, &a3, &a4, &a5));
    w[o2] = (uint64_t)a2;
    w[o3] = (uint64_t)a3;
    w[o4] = (uint64_t)a4;
    w[o5] = (uint64_t)a5;
    return r;
}

static uint64_t bridge_call_vein_xw_wm_set_active_window(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_set_active_window(a0, a1));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_warp_pointer(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_warp_pointer(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_send_client_message(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_send_client_message(a0, a1, a2, a3, a4, a5, a6, a7));
    return r;
}

static uint64_t bridge_call_vein_xw_wm_atom_name(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(vein_xw_wm_atom_name(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_exit_now(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    artery_sys_exit_now(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_raise_nofile(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint32_t a0 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_raise_nofile(a0));
    return r;
}

static uint64_t bridge_call_artery_sys_geteuid(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_sys_geteuid());
    return r;
}

static uint64_t bridge_call_artery_sys_getpid(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_sys_getpid());
    return r;
}

static uint64_t bridge_call_artery_sys_monotonic_ns(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_sys_monotonic_ns());
    return r;
}

static uint64_t bridge_call_artery_sys_realtime_sec(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_sys_realtime_sec());
    return r;
}

static uint64_t bridge_call_artery_pam_open(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pam_open(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_pam_close(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    artery_pam_close(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_pam_authenticate(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a5 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pam_authenticate(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_artery_sys_current_user(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_current_user(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_pam_service_exists(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_pam_service_exists(a0));
    return r;
}

static uint64_t bridge_call_artery_pam_async_submit(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t a0 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pam_async_submit(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_artery_pam_async_poll(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a3 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pam_async_poll(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_artery_pam_async_in_flight(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_pam_async_in_flight());
    return r;
}

static uint64_t bridge_call_artery_sys_socketpair(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_socketpair(a0));
    if ((int32_t)r == 0 && a0) {
        bridge_track_fd(((int32_t *)a0)[0]);
        bridge_track_fd(((int32_t *)a0)[1]);
    }
    return r;
}

static uint64_t bridge_call_artery_sys_peercred(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_peercred(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_artery_sys_unix_listen(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_unix_listen(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_unix_connect(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_unix_connect(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_unix_accept(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_unix_accept(a0));
    return r;
}

static uint64_t bridge_call_artery_sys_fd_read(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_fd_read(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_fd_write(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_fd_write(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_fd_send_with_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_fd_send_with_fd(a0, a1, a2, a3));
    return r;
}

static uint64_t bridge_call_artery_sys_fd_recv_with_fds(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a5 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_fd_recv_with_fds(a0, a1, a2, a3, a4, a5));
    if ((int64_t)r >= 0 && a3 && a5) {
        uint32_t n = *(uint32_t *)a5;
        if (n > a4) n = a4;
        for (uint32_t i = 0; i < n; i++) bridge_track_fd(((int32_t *)a3)[i]);
    }
    return r;
}

static uint64_t bridge_call_artery_sys_fd_close(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_fd_close(a0));
    return r;
}

static uint64_t bridge_call_artery_sys_fd_set_nonblock(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_fd_set_nonblock(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_fd_poll(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_fd_poll(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_unlink(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_unlink(a0));
    return r;
}

static uint64_t bridge_call_artery_sys_validate_unix_socket(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_validate_unix_socket(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_peer_exe(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_peer_exe(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_self_exe(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_self_exe(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_getppid(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_sys_getppid());
    return r;
}

static uint64_t bridge_call_artery_sys_pid_is_same_or_descendant(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_pid_is_same_or_descendant(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_inotify_init(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_sys_inotify_init());
    return r;
}

static uint64_t bridge_call_artery_sys_inotify_add_watch(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_inotify_add_watch(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_inotify_drain(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_inotify_drain(a0));
    return r;
}

static uint64_t bridge_call_artery_sys_inotify_drain_match(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_inotify_drain_match(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_inotify_rm_watch(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_inotify_rm_watch(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_try_wait(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_try_wait(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_kill(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_kill(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_sleep_ms(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint32_t a0 = (uint32_t)bridge_u64(w, &k, word_count);
    artery_sys_sleep_ms(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_flush_stdio(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    artery_sys_flush_stdio();
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_is_debug_build(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_sys_is_debug_build());
    return r;
}

static uint64_t bridge_call_artery_sys_realpath(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_realpath(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_spawn_shell(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a5 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    void *a8 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a9 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a10 = (int32_t)bridge_u64(w, &k, word_count);
    void *a11 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_spawn_shell(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11));
    return r;
}

static uint64_t bridge_call_artery_sys_create_keymap_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_create_keymap_fd(a0, a1));
    bridge_track_fd((int32_t)r);
    return r;
}

static uint64_t bridge_call_artery_sys_eprint_raw(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    artery_sys_eprint_raw(a0, a1);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_pipe(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_pipe(a0));
    if ((int32_t)r == 0 && a0) {
        bridge_track_fd(((int32_t *)a0)[0]);
        bridge_track_fd(((int32_t *)a0)[1]);
    }
    return r;
}

static uint64_t bridge_call_artery_sys_spawn_sh(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a7 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a8 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_spawn_sh(a0, a1, a2, a3, a4, a5, a6, a7, a8));
    return r;
}

static uint64_t bridge_call_artery_sys_fd_write_all(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_fd_write_all(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_file_exists(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_file_exists(a0));
    return r;
}

static uint64_t bridge_call_artery_sys_read_file_bounded(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_read_file_bounded(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_write_file(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_write_file(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_ensure_private_dir_0700(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_ensure_private_dir_0700(a0));
    return r;
}

static uint64_t bridge_call_artery_sys_write_file_exclusive(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_write_file_exclusive(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_write_private_file(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_write_private_file(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_random_bytes(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_random_bytes(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_blit_surface(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a5 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a8 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a9 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a10 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a11 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a12 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a13 = (int32_t)bridge_u64(w, &k, word_count);
    artery_sys_blit_surface(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_blit_surface_alpha(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a5 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a8 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a9 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a10 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a11 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a12 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a13 = (int32_t)bridge_u64(w, &k, word_count);
    uint8_t a14 = (uint8_t)bridge_u64(w, &k, word_count);
    artery_sys_blit_surface_alpha(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_blit_surface_scaled(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a5 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a8 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a9 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a10 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a11 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a12 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a13 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a14 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a15 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a16 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a17 = (int32_t)bridge_u64(w, &k, word_count);
    uint8_t a18 = (uint8_t)bridge_u64(w, &k, word_count);
    artery_sys_blit_surface_scaled(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_fill_rect_alpha(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    uint8_t a8 = (uint8_t)bridge_u64(w, &k, word_count);
    uint8_t a9 = (uint8_t)bridge_u64(w, &k, word_count);
    uint8_t a10 = (uint8_t)bridge_u64(w, &k, word_count);
    uint8_t a11 = (uint8_t)bridge_u64(w, &k, word_count);
    artery_sys_fill_rect_alpha(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_rgba_to_bgra_region(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a5 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a8 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a9 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a10 = (int32_t)bridge_u64(w, &k, word_count);
    artery_sys_rgba_to_bgra_region(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_draw_border_alpha(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a6 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a7 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a8 = (int32_t)bridge_u64(w, &k, word_count);
    uint8_t a9 = (uint8_t)bridge_u64(w, &k, word_count);
    uint8_t a10 = (uint8_t)bridge_u64(w, &k, word_count);
    uint8_t a11 = (uint8_t)bridge_u64(w, &k, word_count);
    uint8_t a12 = (uint8_t)bridge_u64(w, &k, word_count);
    artery_sys_draw_border_alpha(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_scan_desktop_apps(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a2 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_scan_desktop_apps(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_launch_desktop_app_env(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a7 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_launch_desktop_app_env(a0, a1, a2, a3, a4, a5, a6, a7));
    return r;
}

static uint64_t bridge_call_artery_sys_fill_bg(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint8_t a2 = (uint8_t)bridge_u64(w, &k, word_count);
    uint8_t a3 = (uint8_t)bridge_u64(w, &k, word_count);
    uint8_t a4 = (uint8_t)bridge_u64(w, &k, word_count);
    artery_sys_fill_bg(a0, a1, a2, a3, a4);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_sys_sample_status(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_sample_status(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_set_volume(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_set_volume(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_status_async_wake_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_sys_status_async_wake_fd());
    return r;
}

static uint64_t bridge_call_artery_sys_status_async_request(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_sys_status_async_request());
    return r;
}

static uint64_t bridge_call_artery_sys_status_async_set_volume(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_status_async_set_volume(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_sys_status_async_configure_env(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    void *a5 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_status_async_configure_env(a0, a1, a2, a3, a4, a5, a6));
    return r;
}

static uint64_t bridge_call_artery_sys_status_async_poll(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_status_async_poll(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_sys_status_async_cached(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t a1 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_sys_status_async_cached(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_pw_init(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_pw_init());
    return r;
}

static uint64_t bridge_call_artery_pw_probe(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_pw_probe());
    return r;
}

static uint64_t bridge_call_artery_pw_video_create(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(uintptr_t)(artery_pw_video_create(a0, a1, a2, a3, a4, a5));
    return r;
}

static uint64_t bridge_call_artery_pw_video_node_id(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pw_video_node_id(a0));
    return r;
}

static uint64_t bridge_call_artery_pw_video_set_crop(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    artery_pw_video_set_crop(a0, a1, a2, a3, a4);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_pw_video_set_cursor(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a3 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a4 = (int32_t)bridge_u64(w, &k, word_count);
    int32_t a5 = (int32_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a8 = (uint32_t)bridge_u64(w, &k, word_count);
    artery_pw_video_set_cursor(a0, a1, a2, a3, a4, a5, a6, a7, a8);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_pw_video_push_shm(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o5 = k;
    uint64_t n5 = bridge_u64(w, &k, word_count);
    ArteryPwDamage *a5 = (ArteryPwDamage *)calloc(n5 ? (size_t)n5 : 1, sizeof(ArteryPwDamage));
    if (!a5) abort();
    for (size_t i5 = 0; i5 < (size_t)n5; i5++) {
a5[i5].x = (int32_t)bridge_u64(w, &k, word_count);
a5[i5].y = (int32_t)bridge_u64(w, &k, word_count);
a5[i5].w = (int32_t)bridge_u64(w, &k, word_count);
a5[i5].h = (int32_t)bridge_u64(w, &k, word_count);
    }
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a7 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pw_video_push_shm(a0, a1, a2, a3, a4, a5, a6, a7));
    for (size_t i5 = 0; i5 < (size_t)n5; i5++) {
        size_t ob5 = o5 + 1 + i5 * 4;
    w[ob5 + 0] = (uint64_t)(a5[i5].x);
    w[ob5 + 1] = (uint64_t)(a5[i5].y);
    w[ob5 + 2] = (uint64_t)(a5[i5].w);
    w[ob5 + 3] = (uint64_t)(a5[i5].h);
    }
    free(a5);
    return r;
}

static uint64_t bridge_call_artery_pw_video_push_dmabuf(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a3 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o6 = k;
    uint64_t n6 = bridge_u64(w, &k, word_count);
    ArteryPwDamage *a6 = (ArteryPwDamage *)calloc(n6 ? (size_t)n6 : 1, sizeof(ArteryPwDamage));
    if (!a6) abort();
    for (size_t i6 = 0; i6 < (size_t)n6; i6++) {
a6[i6].x = (int32_t)bridge_u64(w, &k, word_count);
a6[i6].y = (int32_t)bridge_u64(w, &k, word_count);
a6[i6].w = (int32_t)bridge_u64(w, &k, word_count);
a6[i6].h = (int32_t)bridge_u64(w, &k, word_count);
    }
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t a8 = (uint64_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pw_video_push_dmabuf(a0, a1, a2, a3, a4, a5, a6, a7, a8));
    for (size_t i6 = 0; i6 < (size_t)n6; i6++) {
        size_t ob6 = o6 + 1 + i6 * 4;
    w[ob6 + 0] = (uint64_t)(a6[i6].x);
    w[ob6 + 1] = (uint64_t)(a6[i6].y);
    w[ob6 + 2] = (uint64_t)(a6[i6].w);
    w[ob6 + 3] = (uint64_t)(a6[i6].h);
    }
    free(a6);
    return r;
}

static uint64_t bridge_call_artery_pw_video_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    artery_pw_video_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_pw_audio_open(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint32_t a0 = (uint32_t)bridge_u64(w, &k, word_count);
    uint32_t a1 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a2 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(uintptr_t)(artery_pw_audio_open(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_pw_audio_write(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pw_audio_write(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_pw_audio_drain(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pw_audio_drain(a0));
    return r;
}

static uint64_t bridge_call_artery_pw_audio_is_done(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pw_audio_is_done(a0));
    return r;
}

static uint64_t bridge_call_artery_pw_audio_destroy(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    artery_pw_audio_destroy(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_pw_decode_vorbis(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a1 = (size_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o3 = k;
    float *a3 = (float *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t o4 = k;
    uint32_t a4 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o5 = k;
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o6 = k;
    uint32_t a6 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_pw_decode_vorbis(a0, a1, a2, &a3, &a4, &a5, &a6));
    w[o3] = (uint64_t)(uintptr_t)a3;
    w[o4] = (uint64_t)a4;
    w[o5] = (uint64_t)a5;
    w[o6] = (uint64_t)a6;
    return r;
}

static uint64_t bridge_call_artery_pw_pcm_free(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    artery_pw_pcm_free(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_dbus_available(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    uint64_t r = (uint64_t)(artery_dbus_available());
    return r;
}

static uint64_t bridge_call_artery_dbus_open(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    int32_t a0 = (int32_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(uintptr_t)(artery_dbus_open(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_dbus_open_private(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(uintptr_t)(artery_dbus_open_private(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_dbus_close(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    artery_dbus_close(a0);
    uint64_t r = 0;
    return r;
}

static uint64_t bridge_call_artery_dbus_close_fds(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a1 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_close_fds(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_dbus_event_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_event_fd(a0));
    return r;
}

static uint64_t bridge_call_artery_dbus_unix_fd(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_unix_fd(a0));
    return r;
}

static uint64_t bridge_call_artery_dbus_unique_name(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a2 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_unique_name(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_dbus_request_name(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_request_name(a0, a1, a2));
    return r;
}

static uint64_t bridge_call_artery_dbus_release_name(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_release_name(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_dbus_add_match(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_add_match(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_dbus_remove_match(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_remove_match(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_dbus_dispatch(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    int32_t a1 = (int32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_dispatch(a0, a1));
    return r;
}

static uint64_t bridge_call_artery_dbus_poll_event(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t o1 = k;
    ArteryDbusEvent a1; memset(&a1, 0, sizeof a1);
a1.kind = (uint32_t)bridge_u64(w, &k, word_count);
a1.serial = (uint32_t)bridge_u64(w, &k, word_count);
a1.reply_serial = (uint32_t)bridge_u64(w, &k, word_count);
a1.body_len = (uint32_t)bridge_u64(w, &k, word_count);
a1.fd_count = (uint32_t)bridge_u64(w, &k, word_count);
a1._pad = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i1_sender = 0; i1_sender < 256; i1_sender++) {
a1.sender[i1_sender] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_path = 0; i1_path < 256; i1_path++) {
a1.path[i1_path] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_iface = 0; i1_iface < 256; i1_iface++) {
a1.iface[i1_iface] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_member = 0; i1_member < 256; i1_member++) {
a1.member[i1_member] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_error_name = 0; i1_error_name < 256; i1_error_name++) {
a1.error_name[i1_error_name] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i1_fds = 0; i1_fds < 16; i1_fds++) {
a1.fds[i1_fds] = (int32_t)bridge_u64(w, &k, word_count);
}
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a3 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_poll_event(a0, &a1, a2, a3));
    {
        size_t ob1 = o1;
w[ob1 + 0] = (uint64_t)(a1.kind);
w[ob1 + 1] = (uint64_t)(a1.serial);
w[ob1 + 2] = (uint64_t)(a1.reply_serial);
w[ob1 + 3] = (uint64_t)(a1.body_len);
w[ob1 + 4] = (uint64_t)(a1.fd_count);
w[ob1 + 5] = (uint64_t)(a1._pad);
for (size_t i1_sender = 0; i1_sender < 256; i1_sender++) {
w[ob1 + 6 + (int64_t)i1_sender * 1] = (uint64_t)(a1.sender[i1_sender]);
}
for (size_t i1_path = 0; i1_path < 256; i1_path++) {
w[ob1 + 262 + (int64_t)i1_path * 1] = (uint64_t)(a1.path[i1_path]);
}
for (size_t i1_iface = 0; i1_iface < 256; i1_iface++) {
w[ob1 + 518 + (int64_t)i1_iface * 1] = (uint64_t)(a1.iface[i1_iface]);
}
for (size_t i1_member = 0; i1_member < 256; i1_member++) {
w[ob1 + 774 + (int64_t)i1_member * 1] = (uint64_t)(a1.member[i1_member]);
}
for (size_t i1_error_name = 0; i1_error_name < 256; i1_error_name++) {
w[ob1 + 1030 + (int64_t)i1_error_name * 1] = (uint64_t)(a1.error_name[i1_error_name]);
}
for (size_t i1_fds = 0; i1_fds < 16; i1_fds++) {
w[ob1 + 1286 + (int64_t)i1_fds * 1] = (uint64_t)(a1.fds[i1_fds]);
}
    }
    return r;
}

static uint64_t bridge_call_artery_dbus_call(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a5 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a6 = (size_t)bridge_u64(w, &k, word_count);
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a8 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a9 = (uint32_t)bridge_u64(w, &k, word_count);
    int32_t a10 = (int32_t)bridge_u64(w, &k, word_count);
    size_t o11 = k;
    ArteryDbusEvent a11; memset(&a11, 0, sizeof a11);
a11.kind = (uint32_t)bridge_u64(w, &k, word_count);
a11.serial = (uint32_t)bridge_u64(w, &k, word_count);
a11.reply_serial = (uint32_t)bridge_u64(w, &k, word_count);
a11.body_len = (uint32_t)bridge_u64(w, &k, word_count);
a11.fd_count = (uint32_t)bridge_u64(w, &k, word_count);
a11._pad = (uint32_t)bridge_u64(w, &k, word_count);
for (size_t i11_sender = 0; i11_sender < 256; i11_sender++) {
a11.sender[i11_sender] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i11_path = 0; i11_path < 256; i11_path++) {
a11.path[i11_path] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i11_iface = 0; i11_iface < 256; i11_iface++) {
a11.iface[i11_iface] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i11_member = 0; i11_member < 256; i11_member++) {
a11.member[i11_member] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i11_error_name = 0; i11_error_name < 256; i11_error_name++) {
a11.error_name[i11_error_name] = (uint8_t)bridge_u64(w, &k, word_count);
}
for (size_t i11_fds = 0; i11_fds < 16; i11_fds++) {
a11.fds[i11_fds] = (int32_t)bridge_u64(w, &k, word_count);
}
    void *a12 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a13 = (size_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_call(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, &a11, a12, a13));
    {
        size_t ob11 = o11;
w[ob11 + 0] = (uint64_t)(a11.kind);
w[ob11 + 1] = (uint64_t)(a11.serial);
w[ob11 + 2] = (uint64_t)(a11.reply_serial);
w[ob11 + 3] = (uint64_t)(a11.body_len);
w[ob11 + 4] = (uint64_t)(a11.fd_count);
w[ob11 + 5] = (uint64_t)(a11._pad);
for (size_t i11_sender = 0; i11_sender < 256; i11_sender++) {
w[ob11 + 6 + (int64_t)i11_sender * 1] = (uint64_t)(a11.sender[i11_sender]);
}
for (size_t i11_path = 0; i11_path < 256; i11_path++) {
w[ob11 + 262 + (int64_t)i11_path * 1] = (uint64_t)(a11.path[i11_path]);
}
for (size_t i11_iface = 0; i11_iface < 256; i11_iface++) {
w[ob11 + 518 + (int64_t)i11_iface * 1] = (uint64_t)(a11.iface[i11_iface]);
}
for (size_t i11_member = 0; i11_member < 256; i11_member++) {
w[ob11 + 774 + (int64_t)i11_member * 1] = (uint64_t)(a11.member[i11_member]);
}
for (size_t i11_error_name = 0; i11_error_name < 256; i11_error_name++) {
w[ob11 + 1030 + (int64_t)i11_error_name * 1] = (uint64_t)(a11.error_name[i11_error_name]);
}
for (size_t i11_fds = 0; i11_fds < 16; i11_fds++) {
w[ob11 + 1286 + (int64_t)i11_fds * 1] = (uint64_t)(a11.fds[i11_fds]);
}
    }
    return r;
}

static uint64_t bridge_call_artery_dbus_send_call(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a5 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a6 = (size_t)bridge_u64(w, &k, word_count);
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a8 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a9 = (uint32_t)bridge_u64(w, &k, word_count);
    size_t o10 = k;
    uint32_t a10 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_send_call(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, &a10));
    w[o10] = (uint64_t)a10;
    return r;
}

static uint64_t bridge_call_artery_dbus_send_reply(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a4 = (size_t)bridge_u64(w, &k, word_count);
    uint32_t a5 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a6 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_send_reply(a0, a1, a2, a3, a4, a5, a6, a7));
    return r;
}

static uint64_t bridge_call_artery_dbus_send_error(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a2 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_send_error(a0, a1, a2, a3, a4));
    return r;
}

static uint64_t bridge_call_artery_dbus_emit_signal(uint64_t *w, size_t word_count) {
    size_t k = 0;
    (void)k; (void)word_count;
    void *a0 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a1 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a2 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a3 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a4 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    void *a5 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    size_t a6 = (size_t)bridge_u64(w, &k, word_count);
    uint32_t a7 = (uint32_t)bridge_u64(w, &k, word_count);
    void *a8 = (void *)(uintptr_t)bridge_u64(w, &k, word_count);
    uint32_t a9 = (uint32_t)bridge_u64(w, &k, word_count);
    uint64_t r = (uint64_t)(artery_dbus_emit_signal(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9));
    return r;
}

uint64_t blood_vein_native_call(const char *name, uint64_t *words, uint64_t word_count) {
    if (!name || (!words && word_count != 0)) { fprintf(stderr, "blood_vein_native: invalid call\n"); abort(); }
    if (strcmp(name, "vein_probe_abi") == 0) { return bridge_call_vein_probe_abi(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_display_create") == 0) { return bridge_call_vein_wl_display_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_display_destroy") == 0) { return bridge_call_vein_wl_display_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_display_add_socket") == 0) { return bridge_call_vein_wl_display_add_socket(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_display_add_socket_auto") == 0) { return bridge_call_vein_wl_display_add_socket_auto(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_display_get_fd") == 0) { return bridge_call_vein_wl_display_get_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_client_create_fd") == 0) { return bridge_call_vein_wl_client_create_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_client_set_caps") == 0) { return bridge_call_vein_wl_client_set_caps(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_client_get_creds") == 0) { return bridge_call_vein_wl_client_get_creds(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_client_destroy") == 0) { return bridge_call_vein_wl_client_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_global_create") == 0) { return bridge_call_vein_wl_global_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_global_destroy") == 0) { return bridge_call_vein_wl_global_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_set_default_output") == 0) { return bridge_call_vein_wl_set_default_output(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_set_dmabuf_feedback") == 0) { return bridge_call_vein_wl_set_dmabuf_feedback(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_add_output_global") == 0) { return bridge_call_vein_wl_add_output_global(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_set_output_scale") == 0) { return bridge_call_vein_wl_set_output_scale(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_set_output_hdr") == 0) { return bridge_call_vein_wl_set_output_hdr(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_set_surface_output") == 0) { return bridge_call_vein_wl_set_surface_output(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_obj_color_id") == 0) { return bridge_call_vein_wl_obj_color_id(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_obj_output_id") == 0) { return bridge_call_vein_wl_obj_output_id(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_upsert_toplevel_snap") == 0) { return bridge_call_vein_wl_upsert_toplevel_snap(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_remove_toplevel_snap") == 0) { return bridge_call_vein_wl_remove_toplevel_snap(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_obj_window_id") == 0) { return bridge_call_vein_wl_obj_window_id(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_dispatch_once") == 0) { return bridge_call_vein_wl_dispatch_once(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_flush_clients") == 0) { return bridge_call_vein_wl_flush_clients(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_event_count") == 0) { return bridge_call_vein_wl_event_count(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_pop_event") == 0) { return bridge_call_vein_wl_pop_event(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_resource_create_server") == 0) { return bridge_call_vein_wl_resource_create_server(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_resource_destroy") == 0) { return bridge_call_vein_wl_resource_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_post_event") == 0) { return bridge_call_vein_wl_post_event(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_post_error") == 0) { return bridge_call_vein_wl_post_error(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_post_no_memory") == 0) { return bridge_call_vein_wl_post_no_memory(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_obj_version") == 0) { return bridge_call_vein_wl_obj_version(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_obj_iface") == 0) { return bridge_call_vein_wl_obj_iface(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_obj_client") == 0) { return bridge_call_vein_wl_obj_client(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_shm_init") == 0) { return bridge_call_vein_wl_shm_init(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_shm_copy_buffer") == 0) { return bridge_call_vein_wl_shm_copy_buffer(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_shm_buffer_meta") == 0) { return bridge_call_vein_wl_shm_buffer_meta(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_shm_buffer_size") == 0) { return bridge_call_vein_wl_shm_buffer_size(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_shm_write_buffer") == 0) { return bridge_call_vein_wl_shm_write_buffer(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_create_memfd_with_bytes") == 0) { return bridge_call_vein_wl_create_memfd_with_bytes(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_fd_is_unix_listening_socket") == 0) { return bridge_call_vein_wl_fd_is_unix_listening_socket(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_fd_is_watchable_close_fd") == 0) { return bridge_call_vein_wl_fd_is_watchable_close_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_wl_close_fd") == 0) { return bridge_call_vein_wl_close_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_test_socketpair_client_run") == 0) { return bridge_call_vein_test_socketpair_client_run(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_open") == 0) { return bridge_call_vein_seat_open(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_close") == 0) { return bridge_call_vein_seat_close(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_get_fd") == 0) { return bridge_call_vein_seat_get_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_dispatch") == 0) { return bridge_call_vein_seat_dispatch(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_switch_session") == 0) { return bridge_call_vein_seat_switch_session(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_open_device") == 0) { return bridge_call_vein_seat_open_device(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_close_device") == 0) { return bridge_call_vein_seat_close_device(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_pop_event") == 0) { return bridge_call_vein_seat_pop_event(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_name") == 0) { return bridge_call_vein_seat_name(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_is_active") == 0) { return bridge_call_vein_seat_is_active(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_socketpair_unix") == 0) { return bridge_call_vein_seat_socketpair_unix(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_fd_read") == 0) { return bridge_call_vein_seat_fd_read(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_fd_write") == 0) { return bridge_call_vein_seat_fd_write(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_fd_write_with_fd") == 0) { return bridge_call_vein_seat_fd_write_with_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_seat_fd_close") == 0) { return bridge_call_vein_seat_fd_close(words, (size_t)word_count); }
    if (strcmp(name, "vein_udev_enum_drm") == 0) { return bridge_call_vein_udev_enum_drm(words, (size_t)word_count); }
    if (strcmp(name, "vein_udev_enum_input") == 0) { return bridge_call_vein_udev_enum_input(words, (size_t)word_count); }
    if (strcmp(name, "vein_udev_monitor_open") == 0) { return bridge_call_vein_udev_monitor_open(words, (size_t)word_count); }
    if (strcmp(name, "vein_udev_monitor_close") == 0) { return bridge_call_vein_udev_monitor_close(words, (size_t)word_count); }
    if (strcmp(name, "vein_udev_monitor_get_fd") == 0) { return bridge_call_vein_udev_monitor_get_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_udev_monitor_pop_event") == 0) { return bridge_call_vein_udev_monitor_pop_event(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_create") == 0) { return bridge_call_vein_input_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_destroy") == 0) { return bridge_call_vein_input_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_get_fd") == 0) { return bridge_call_vein_input_get_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_dispatch") == 0) { return bridge_call_vein_input_dispatch(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_pop_event") == 0) { return bridge_call_vein_input_pop_event(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_suspend") == 0) { return bridge_call_vein_input_suspend(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_resume") == 0) { return bridge_call_vein_input_resume(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_device_name") == 0) { return bridge_call_vein_input_device_name(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_device_ids") == 0) { return bridge_call_vein_input_device_ids(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_device_config_i32") == 0) { return bridge_call_vein_input_device_config_i32(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_device_config_f64") == 0) { return bridge_call_vein_input_device_config_f64(words, (size_t)word_count); }
    if (strcmp(name, "vein_input_device_config_calib_matrix") == 0) { return bridge_call_vein_input_device_config_calib_matrix(words, (size_t)word_count); }
    if (strcmp(name, "vein_xkb_create_rmlvo") == 0) { return bridge_call_vein_xkb_create_rmlvo(words, (size_t)word_count); }
    if (strcmp(name, "vein_xkb_keymap_from_fd_safe") == 0) { return bridge_call_vein_xkb_keymap_from_fd_safe(words, (size_t)word_count); }
    if (strcmp(name, "vein_xkb_destroy") == 0) { return bridge_call_vein_xkb_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_xkb_feed_key") == 0) { return bridge_call_vein_xkb_feed_key(words, (size_t)word_count); }
    if (strcmp(name, "vein_xkb_get_mods") == 0) { return bridge_call_vein_xkb_get_mods(words, (size_t)word_count); }
    if (strcmp(name, "vein_xkb_export_keymap_memfd") == 0) { return bridge_call_vein_xkb_export_keymap_memfd(words, (size_t)word_count); }
    if (strcmp(name, "vein_xkb_create_test_memfd") == 0) { return bridge_call_vein_xkb_create_test_memfd(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_open_fd") == 0) { return bridge_call_vein_drm_open_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_close") == 0) { return bridge_call_vein_drm_close(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_get_fd") == 0) { return bridge_call_vein_drm_get_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_snapshot_state") == 0) { return bridge_call_vein_drm_snapshot_state(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_restore_state") == 0) { return bridge_call_vein_drm_restore_state(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_enum_connectors") == 0) { return bridge_call_vein_drm_enum_connectors(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_get_connector_modes") == 0) { return bridge_call_vein_drm_get_connector_modes(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_enum_crtcs") == 0) { return bridge_call_vein_drm_enum_crtcs(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_enum_planes") == 0) { return bridge_call_vein_drm_enum_planes(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_enum_plane_formats") == 0) { return bridge_call_vein_drm_enum_plane_formats(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_set_vrr") == 0) { return bridge_call_vein_drm_set_vrr(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_set_dpms") == 0) { return bridge_call_vein_drm_set_dpms(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_set_hdr_metadata") == 0) { return bridge_call_vein_drm_set_hdr_metadata(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_set_gamma_lut") == 0) { return bridge_call_vein_drm_set_gamma_lut(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_set_ctm") == 0) { return bridge_call_vein_drm_set_ctm(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_atomic_modeset_commit") == 0) { return bridge_call_vein_drm_atomic_modeset_commit(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_handle_events") == 0) { return bridge_call_vein_drm_handle_events(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_pop_flip_event") == 0) { return bridge_call_vein_drm_pop_flip_event(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_create_lease") == 0) { return bridge_call_vein_drm_create_lease(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_revoke_lease") == 0) { return bridge_call_vein_drm_revoke_lease(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_drop_master_safe") == 0) { return bridge_call_vein_drm_drop_master_safe(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_present_dumb") == 0) { return bridge_call_vein_drm_present_dumb(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_present_dumb_region") == 0) { return bridge_call_vein_drm_present_dumb_region(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_move_cursor") == 0) { return bridge_call_vein_drm_move_cursor(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_set_cursor_image") == 0) { return bridge_call_vein_drm_set_cursor_image(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_get_gamma_size") == 0) { return bridge_call_vein_drm_get_gamma_size(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_device_rdev") == 0) { return bridge_call_vein_drm_device_rdev(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_add_fb_from_dmabuf") == 0) { return bridge_call_vein_drm_add_fb_from_dmabuf(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_add_fb_from_dmabuf_planes") == 0) { return bridge_call_vein_drm_add_fb_from_dmabuf_planes(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_rm_fb") == 0) { return bridge_call_vein_drm_rm_fb(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_present_fb") == 0) { return bridge_call_vein_drm_present_fb(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_try_page_flip") == 0) { return bridge_call_vein_drm_try_page_flip(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_try_page_flip_ex") == 0) { return bridge_call_vein_drm_try_page_flip_ex(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_has_async_page_flip") == 0) { return bridge_call_vein_drm_has_async_page_flip(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_has_syncobj_timeline") == 0) { return bridge_call_vein_drm_has_syncobj_timeline(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_syncobj_import") == 0) { return bridge_call_vein_drm_syncobj_import(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_syncobj_destroy") == 0) { return bridge_call_vein_drm_syncobj_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_syncobj_wait") == 0) { return bridge_call_vein_drm_syncobj_wait(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_syncobj_wait_poll") == 0) { return bridge_call_vein_drm_syncobj_wait_poll(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_syncobj_export_eventfd") == 0) { return bridge_call_vein_drm_syncobj_export_eventfd(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_syncobj_signal") == 0) { return bridge_call_vein_drm_syncobj_signal(words, (size_t)word_count); }
    if (strcmp(name, "vein_drm_parse_edid") == 0) { return bridge_call_vein_drm_parse_edid(words, (size_t)word_count); }
    if (strcmp(name, "vein_gbm_create_device") == 0) { return bridge_call_vein_gbm_create_device(words, (size_t)word_count); }
    if (strcmp(name, "vein_gbm_destroy_device") == 0) { return bridge_call_vein_gbm_destroy_device(words, (size_t)word_count); }
    if (strcmp(name, "vein_gbm_bo_create") == 0) { return bridge_call_vein_gbm_bo_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_gbm_bo_destroy") == 0) { return bridge_call_vein_gbm_bo_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_create_surfaceless") == 0) { return bridge_call_vein_gles_create_surfaceless(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_create_gbm") == 0) { return bridge_call_vein_gles_create_gbm(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_destroy") == 0) { return bridge_call_vein_gles_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_make_current") == 0) { return bridge_call_vein_gles_make_current(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_is_gles3") == 0) { return bridge_call_vein_gles_is_gles3(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_background_effects_available") == 0) { return bridge_call_vein_gles_background_effects_available(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_create_fbo") == 0) { return bridge_call_vein_gles_create_fbo(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_create_scanout_fbo") == 0) { return bridge_call_vein_gles_create_scanout_fbo(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_destroy_fbo") == 0) { return bridge_call_vein_gles_destroy_fbo(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_bind_fbo") == 0) { return bridge_call_vein_gles_bind_fbo(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_finish") == 0) { return bridge_call_vein_gles_finish(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_query_dmabuf_formats") == 0) { return bridge_call_vein_gles_query_dmabuf_formats(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_upload_shm") == 0) { return bridge_call_vein_gles_upload_shm(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_update_shm") == 0) { return bridge_call_vein_gles_update_shm(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_import_dmabuf") == 0) { return bridge_call_vein_gles_import_dmabuf(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_destroy_texture") == 0) { return bridge_call_vein_gles_destroy_texture(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_clear") == 0) { return bridge_call_vein_gles_clear(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_set_scissor") == 0) { return bridge_call_vein_gles_set_scissor(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_disable_scissor") == 0) { return bridge_call_vein_gles_disable_scissor(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_draw_solid") == 0) { return bridge_call_vein_gles_draw_solid(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_draw_texture") == 0) { return bridge_call_vein_gles_draw_texture(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_blur_region") == 0) { return bridge_call_vein_gles_blur_region(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_read_pixels") == 0) { return bridge_call_vein_gles_read_pixels(words, (size_t)word_count); }
    if (strcmp(name, "vein_gles_export_dmabuf") == 0) { return bridge_call_vein_gles_export_dmabuf(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_create") == 0) { return bridge_call_vein_vk_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_destroy") == 0) { return bridge_call_vein_vk_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_has_dmabuf_import") == 0) { return bridge_call_vein_vk_has_dmabuf_import(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_has_ycbcr") == 0) { return bridge_call_vein_vk_has_ycbcr(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_has_external_semaphore") == 0) { return bridge_call_vein_vk_has_external_semaphore(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_device_name") == 0) { return bridge_call_vein_vk_device_name(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_create_target") == 0) { return bridge_call_vein_vk_create_target(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_create_scanout_target") == 0) { return bridge_call_vein_vk_create_scanout_target(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_destroy_target") == 0) { return bridge_call_vein_vk_destroy_target(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_query_dmabuf_formats") == 0) { return bridge_call_vein_vk_query_dmabuf_formats(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_upload_shm") == 0) { return bridge_call_vein_vk_upload_shm(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_update_shm") == 0) { return bridge_call_vein_vk_update_shm(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_import_dmabuf") == 0) { return bridge_call_vein_vk_import_dmabuf(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_destroy_texture") == 0) { return bridge_call_vein_vk_destroy_texture(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_upload_lut") == 0) { return bridge_call_vein_vk_upload_lut(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_clear_lut") == 0) { return bridge_call_vein_vk_clear_lut(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_has_lut") == 0) { return bridge_call_vein_vk_has_lut(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_begin_frame") == 0) { return bridge_call_vein_vk_begin_frame(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_draw_solid") == 0) { return bridge_call_vein_vk_draw_solid(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_draw_texture") == 0) { return bridge_call_vein_vk_draw_texture(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_capture_and_blur") == 0) { return bridge_call_vein_vk_capture_and_blur(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_end_frame") == 0) { return bridge_call_vein_vk_end_frame(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_end_frame_nosync") == 0) { return bridge_call_vein_vk_end_frame_nosync(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_read_pixels") == 0) { return bridge_call_vein_vk_read_pixels(words, (size_t)word_count); }
    if (strcmp(name, "vein_vk_read_pixels_bgra") == 0) { return bridge_call_vein_vk_read_pixels_bgra(words, (size_t)word_count); }
    if (strcmp(name, "vein_nested_create") == 0) { return bridge_call_vein_nested_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_nested_destroy") == 0) { return bridge_call_vein_nested_destroy(words, (size_t)word_count); }
    if (strcmp(name, "vein_nested_get_fd") == 0) { return bridge_call_vein_nested_get_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_nested_dispatch") == 0) { return bridge_call_vein_nested_dispatch(words, (size_t)word_count); }
    if (strcmp(name, "vein_nested_pop_event") == 0) { return bridge_call_vein_nested_pop_event(words, (size_t)word_count); }
    if (strcmp(name, "vein_nested_present_shm") == 0) { return bridge_call_vein_nested_present_shm(words, (size_t)word_count); }
    if (strcmp(name, "vein_nested_set_title") == 0) { return bridge_call_vein_nested_set_title(words, (size_t)word_count); }
    if (strcmp(name, "vein_nested_shortcuts_inhibited") == 0) { return bridge_call_vein_nested_shortcuts_inhibited(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_clock_monotonic_ns") == 0) { return bridge_call_vein_loop_clock_monotonic_ns(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_epoll_create") == 0) { return bridge_call_vein_loop_epoll_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_epoll_add") == 0) { return bridge_call_vein_loop_epoll_add(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_epoll_mod") == 0) { return bridge_call_vein_loop_epoll_mod(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_epoll_del") == 0) { return bridge_call_vein_loop_epoll_del(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_epoll_close") == 0) { return bridge_call_vein_loop_epoll_close(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_close_fd") == 0) { return bridge_call_vein_loop_close_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_timer_create") == 0) { return bridge_call_vein_loop_timer_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_timer_set") == 0) { return bridge_call_vein_loop_timer_set(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_timer_disarm") == 0) { return bridge_call_vein_loop_timer_disarm(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_timer_read") == 0) { return bridge_call_vein_loop_timer_read(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_signal_create") == 0) { return bridge_call_vein_loop_signal_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_signal_read") == 0) { return bridge_call_vein_loop_signal_read(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_waker_create") == 0) { return bridge_call_vein_loop_waker_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_waker_wake") == 0) { return bridge_call_vein_loop_waker_wake(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_waker_drain") == 0) { return bridge_call_vein_loop_waker_drain(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_poll") == 0) { return bridge_call_vein_loop_poll(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_test_memfd_create") == 0) { return bridge_call_vein_loop_test_memfd_create(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_test_memfd_truncate") == 0) { return bridge_call_vein_loop_test_memfd_truncate(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_test_memfd_write") == 0) { return bridge_call_vein_loop_test_memfd_write(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_test_memfd_close") == 0) { return bridge_call_vein_loop_test_memfd_close(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_test_socketpair") == 0) { return bridge_call_vein_loop_test_socketpair(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_test_shm_client_hello") == 0) { return bridge_call_vein_loop_test_shm_client_hello(words, (size_t)word_count); }
    if (strcmp(name, "vein_loop_test_shm_client_attach") == 0) { return bridge_call_vein_loop_test_shm_client_attach(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_probe_ei_portal") == 0) { return bridge_call_vein_xw_probe_ei_portal(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_socketpair") == 0) { return bridge_call_vein_xw_socketpair(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_pipe") == 0) { return bridge_call_vein_xw_pipe(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_spawn") == 0) { return bridge_call_vein_xw_spawn(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_read_display_fd") == 0) { return bridge_call_vein_xw_read_display_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_waitpid") == 0) { return bridge_call_vein_xw_waitpid(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_kill") == 0) { return bridge_call_vein_xw_kill(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_sleep_ms") == 0) { return bridge_call_vein_xw_sleep_ms(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_close_fd") == 0) { return bridge_call_vein_xw_close_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_connect") == 0) { return bridge_call_vein_xw_wm_connect(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_disconnect") == 0) { return bridge_call_vein_xw_wm_disconnect(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_fd") == 0) { return bridge_call_vein_xw_wm_fd(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_root") == 0) { return bridge_call_vein_xw_wm_root(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_window") == 0) { return bridge_call_vein_xw_wm_window(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_atom") == 0) { return bridge_call_vein_xw_wm_atom(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_poll_event") == 0) { return bridge_call_vein_xw_wm_poll_event(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_flush") == 0) { return bridge_call_vein_xw_wm_flush(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_map_window") == 0) { return bridge_call_vein_xw_wm_map_window(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_unmap_window") == 0) { return bridge_call_vein_xw_wm_unmap_window(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_configure_window") == 0) { return bridge_call_vein_xw_wm_configure_window(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_set_focus") == 0) { return bridge_call_vein_xw_wm_set_focus(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_send_delete") == 0) { return bridge_call_vein_xw_wm_send_delete(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_grab_keyboard") == 0) { return bridge_call_vein_xw_wm_grab_keyboard(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_ungrab_keyboard") == 0) { return bridge_call_vein_xw_wm_ungrab_keyboard(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_property_u32") == 0) { return bridge_call_vein_xw_wm_get_property_u32(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_property_u64") == 0) { return bridge_call_vein_xw_wm_get_property_u64(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_property_text") == 0) { return bridge_call_vein_xw_wm_get_property_text(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_window_attrs") == 0) { return bridge_call_vein_xw_wm_get_window_attrs(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_set_net_wm_state") == 0) { return bridge_call_vein_xw_wm_set_net_wm_state(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_set_xsettings") == 0) { return bridge_call_vein_xw_wm_set_xsettings(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_set_selection_owner") == 0) { return bridge_call_vein_xw_wm_set_selection_owner(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_clear_selection_owner") == 0) { return bridge_call_vein_xw_wm_clear_selection_owner(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_selection_owner") == 0) { return bridge_call_vein_xw_wm_get_selection_owner(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_convert_selection") == 0) { return bridge_call_vein_xw_wm_convert_selection(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_change_property_bytes") == 0) { return bridge_call_vein_xw_wm_change_property_bytes(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_change_property_atoms") == 0) { return bridge_call_vein_xw_wm_change_property_atoms(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_change_property_u32") == 0) { return bridge_call_vein_xw_wm_change_property_u32(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_delete_property") == 0) { return bridge_call_vein_xw_wm_delete_property(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_property_bytes") == 0) { return bridge_call_vein_xw_wm_get_property_bytes(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_property_atoms") == 0) { return bridge_call_vein_xw_wm_get_property_atoms(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_send_selection_notify") == 0) { return bridge_call_vein_xw_wm_send_selection_notify(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_select_window_events") == 0) { return bridge_call_vein_xw_wm_select_window_events(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_wm_class") == 0) { return bridge_call_vein_xw_wm_get_wm_class(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_size_hints") == 0) { return bridge_call_vein_xw_wm_get_size_hints(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_transient_for") == 0) { return bridge_call_vein_xw_wm_get_transient_for(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_net_wm_state") == 0) { return bridge_call_vein_xw_wm_get_net_wm_state(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_window_type_floating") == 0) { return bridge_call_vein_xw_wm_get_window_type_floating(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_get_fullscreen_monitors") == 0) { return bridge_call_vein_xw_wm_get_fullscreen_monitors(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_set_active_window") == 0) { return bridge_call_vein_xw_wm_set_active_window(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_warp_pointer") == 0) { return bridge_call_vein_xw_wm_warp_pointer(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_send_client_message") == 0) { return bridge_call_vein_xw_wm_send_client_message(words, (size_t)word_count); }
    if (strcmp(name, "vein_xw_wm_atom_name") == 0) { return bridge_call_vein_xw_wm_atom_name(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_exit_now") == 0) { return bridge_call_artery_sys_exit_now(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_raise_nofile") == 0) { return bridge_call_artery_sys_raise_nofile(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_geteuid") == 0) { return bridge_call_artery_sys_geteuid(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_getpid") == 0) { return bridge_call_artery_sys_getpid(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_monotonic_ns") == 0) { return bridge_call_artery_sys_monotonic_ns(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_realtime_sec") == 0) { return bridge_call_artery_sys_realtime_sec(words, (size_t)word_count); }
    if (strcmp(name, "artery_pam_open") == 0) { return bridge_call_artery_pam_open(words, (size_t)word_count); }
    if (strcmp(name, "artery_pam_close") == 0) { return bridge_call_artery_pam_close(words, (size_t)word_count); }
    if (strcmp(name, "artery_pam_authenticate") == 0) { return bridge_call_artery_pam_authenticate(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_current_user") == 0) { return bridge_call_artery_sys_current_user(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_pam_service_exists") == 0) { return bridge_call_artery_sys_pam_service_exists(words, (size_t)word_count); }
    if (strcmp(name, "artery_pam_async_submit") == 0) { return bridge_call_artery_pam_async_submit(words, (size_t)word_count); }
    if (strcmp(name, "artery_pam_async_poll") == 0) { return bridge_call_artery_pam_async_poll(words, (size_t)word_count); }
    if (strcmp(name, "artery_pam_async_in_flight") == 0) { return bridge_call_artery_pam_async_in_flight(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_socketpair") == 0) { return bridge_call_artery_sys_socketpair(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_peercred") == 0) { return bridge_call_artery_sys_peercred(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_unix_listen") == 0) { return bridge_call_artery_sys_unix_listen(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_unix_connect") == 0) { return bridge_call_artery_sys_unix_connect(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_unix_accept") == 0) { return bridge_call_artery_sys_unix_accept(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fd_read") == 0) { return bridge_call_artery_sys_fd_read(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fd_write") == 0) { return bridge_call_artery_sys_fd_write(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fd_send_with_fd") == 0) { return bridge_call_artery_sys_fd_send_with_fd(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fd_recv_with_fds") == 0) { return bridge_call_artery_sys_fd_recv_with_fds(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fd_close") == 0) { return bridge_call_artery_sys_fd_close(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fd_set_nonblock") == 0) { return bridge_call_artery_sys_fd_set_nonblock(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fd_poll") == 0) { return bridge_call_artery_sys_fd_poll(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_unlink") == 0) { return bridge_call_artery_sys_unlink(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_validate_unix_socket") == 0) { return bridge_call_artery_sys_validate_unix_socket(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_peer_exe") == 0) { return bridge_call_artery_sys_peer_exe(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_self_exe") == 0) { return bridge_call_artery_sys_self_exe(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_getppid") == 0) { return bridge_call_artery_sys_getppid(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_pid_is_same_or_descendant") == 0) { return bridge_call_artery_sys_pid_is_same_or_descendant(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_inotify_init") == 0) { return bridge_call_artery_sys_inotify_init(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_inotify_add_watch") == 0) { return bridge_call_artery_sys_inotify_add_watch(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_inotify_drain") == 0) { return bridge_call_artery_sys_inotify_drain(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_inotify_drain_match") == 0) { return bridge_call_artery_sys_inotify_drain_match(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_inotify_rm_watch") == 0) { return bridge_call_artery_sys_inotify_rm_watch(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_try_wait") == 0) { return bridge_call_artery_sys_try_wait(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_kill") == 0) { return bridge_call_artery_sys_kill(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_sleep_ms") == 0) { return bridge_call_artery_sys_sleep_ms(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_flush_stdio") == 0) { return bridge_call_artery_sys_flush_stdio(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_is_debug_build") == 0) { return bridge_call_artery_sys_is_debug_build(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_realpath") == 0) { return bridge_call_artery_sys_realpath(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_spawn_shell") == 0) { return bridge_call_artery_sys_spawn_shell(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_create_keymap_fd") == 0) { return bridge_call_artery_sys_create_keymap_fd(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_eprint_raw") == 0) { return bridge_call_artery_sys_eprint_raw(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_pipe") == 0) { return bridge_call_artery_sys_pipe(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_spawn_sh") == 0) { return bridge_call_artery_sys_spawn_sh(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fd_write_all") == 0) { return bridge_call_artery_sys_fd_write_all(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_file_exists") == 0) { return bridge_call_artery_sys_file_exists(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_read_file_bounded") == 0) { return bridge_call_artery_sys_read_file_bounded(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_write_file") == 0) { return bridge_call_artery_sys_write_file(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_ensure_private_dir_0700") == 0) { return bridge_call_artery_sys_ensure_private_dir_0700(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_write_file_exclusive") == 0) { return bridge_call_artery_sys_write_file_exclusive(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_write_private_file") == 0) { return bridge_call_artery_sys_write_private_file(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_random_bytes") == 0) { return bridge_call_artery_sys_random_bytes(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_blit_surface") == 0) { return bridge_call_artery_sys_blit_surface(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_blit_surface_alpha") == 0) { return bridge_call_artery_sys_blit_surface_alpha(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_blit_surface_scaled") == 0) { return bridge_call_artery_sys_blit_surface_scaled(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fill_rect_alpha") == 0) { return bridge_call_artery_sys_fill_rect_alpha(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_rgba_to_bgra_region") == 0) { return bridge_call_artery_sys_rgba_to_bgra_region(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_draw_border_alpha") == 0) { return bridge_call_artery_sys_draw_border_alpha(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_scan_desktop_apps") == 0) { return bridge_call_artery_sys_scan_desktop_apps(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_launch_desktop_app_env") == 0) { return bridge_call_artery_sys_launch_desktop_app_env(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_fill_bg") == 0) { return bridge_call_artery_sys_fill_bg(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_sample_status") == 0) { return bridge_call_artery_sys_sample_status(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_set_volume") == 0) { return bridge_call_artery_sys_set_volume(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_status_async_wake_fd") == 0) { return bridge_call_artery_sys_status_async_wake_fd(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_status_async_request") == 0) { return bridge_call_artery_sys_status_async_request(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_status_async_set_volume") == 0) { return bridge_call_artery_sys_status_async_set_volume(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_status_async_configure_env") == 0) { return bridge_call_artery_sys_status_async_configure_env(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_status_async_poll") == 0) { return bridge_call_artery_sys_status_async_poll(words, (size_t)word_count); }
    if (strcmp(name, "artery_sys_status_async_cached") == 0) { return bridge_call_artery_sys_status_async_cached(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_init") == 0) { return bridge_call_artery_pw_init(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_probe") == 0) { return bridge_call_artery_pw_probe(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_video_create") == 0) { return bridge_call_artery_pw_video_create(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_video_node_id") == 0) { return bridge_call_artery_pw_video_node_id(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_video_set_crop") == 0) { return bridge_call_artery_pw_video_set_crop(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_video_set_cursor") == 0) { return bridge_call_artery_pw_video_set_cursor(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_video_push_shm") == 0) { return bridge_call_artery_pw_video_push_shm(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_video_push_dmabuf") == 0) { return bridge_call_artery_pw_video_push_dmabuf(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_video_destroy") == 0) { return bridge_call_artery_pw_video_destroy(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_audio_open") == 0) { return bridge_call_artery_pw_audio_open(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_audio_write") == 0) { return bridge_call_artery_pw_audio_write(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_audio_drain") == 0) { return bridge_call_artery_pw_audio_drain(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_audio_is_done") == 0) { return bridge_call_artery_pw_audio_is_done(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_audio_destroy") == 0) { return bridge_call_artery_pw_audio_destroy(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_decode_vorbis") == 0) { return bridge_call_artery_pw_decode_vorbis(words, (size_t)word_count); }
    if (strcmp(name, "artery_pw_pcm_free") == 0) { return bridge_call_artery_pw_pcm_free(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_available") == 0) { return bridge_call_artery_dbus_available(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_open") == 0) { return bridge_call_artery_dbus_open(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_open_private") == 0) { return bridge_call_artery_dbus_open_private(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_close") == 0) { return bridge_call_artery_dbus_close(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_close_fds") == 0) { return bridge_call_artery_dbus_close_fds(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_event_fd") == 0) { return bridge_call_artery_dbus_event_fd(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_unix_fd") == 0) { return bridge_call_artery_dbus_unix_fd(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_unique_name") == 0) { return bridge_call_artery_dbus_unique_name(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_request_name") == 0) { return bridge_call_artery_dbus_request_name(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_release_name") == 0) { return bridge_call_artery_dbus_release_name(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_add_match") == 0) { return bridge_call_artery_dbus_add_match(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_remove_match") == 0) { return bridge_call_artery_dbus_remove_match(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_dispatch") == 0) { return bridge_call_artery_dbus_dispatch(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_poll_event") == 0) { return bridge_call_artery_dbus_poll_event(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_call") == 0) { return bridge_call_artery_dbus_call(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_send_call") == 0) { return bridge_call_artery_dbus_send_call(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_send_reply") == 0) { return bridge_call_artery_dbus_send_reply(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_send_error") == 0) { return bridge_call_artery_dbus_send_error(words, (size_t)word_count); }
    if (strcmp(name, "artery_dbus_emit_signal") == 0) { return bridge_call_artery_dbus_emit_signal(words, (size_t)word_count); }
    fprintf(stderr, "blood_vein_native: unknown symbol %s\n", name);
    abort();
}
