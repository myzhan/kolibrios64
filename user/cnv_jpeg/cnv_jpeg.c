//*****************************************************************************
// JPEG to RAW convert plugin - for zSea image viewer
// Copyright (c) 2008, 2009, Evgeny Grechnikov aka Diamond
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//	 * Redistributions of source code must retain the above copyright
//	   notice, this list of conditions and the following disclaimer.
//	 * Redistributions in binary form must reproduce the above copyright
//	   notice, this list of conditions and the following disclaimer in the
//	   documentation and/or other materials provided with the distribution.
//	 * Neither the name of the <organization> nor the
//	   names of its contributors may be used to endorse or promote products
//	   derived from this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY Evgeny Grechnikov ''AS IS'' AND ANY
// EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL <copyright holder> BE LIABLE FOR ANY
// DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
// (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
// LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
// ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
// SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//*****************************************************************************
// Included by common/jpeg/native.c when building zSea's converter.
// Keep IJG's input, error and color adapters shared with KIV, while
// reserving scratch space independently of the caller's heap.
#include "zsea-raw.h"
extern long process_call(long,long);

static void *arena_alloc(j_common_ptr cinfo, size_t bytes)
{
    struct jpeg_arena *arena = cinfo->client_data;
    if (bytes > JPEG_HEAP_LIMIT - arena->used)
        goto fail;
    bytes = (bytes + 15) & ~(size_t)15;
    if (bytes > arena->mapped) {
        size_t capacity = bytes < 65536 ? 65536 : bytes;
        long address = process_call(48, capacity + 16);
        if (address <= 0)
            goto fail;
        *(unsigned char **)address = arena->blocks;
        arena->blocks = (unsigned char *)address;
        arena->base = arena->blocks + 16;
        arena->mapped = capacity;
    }
    void *result = arena->base;
    arena->base += bytes;
    arena->mapped -= bytes;
    arena->used += bytes;
    return result;
fail:
    arena->allocation_failed = 1;
    return NULL;
}

int Check_Header(Request *request)
{
    if (!request)
        return 1;
    request->raw = NULL;
    return request->status = !request->input || request->length < 2 ||
        request->input[0] != 0xff || request->input[1] != 0xd8;
}

static int decode_raw(Request *r, struct jpeg_arena *arena)
{
    struct jpeg_decompress_struct decoder;
    struct jpeg_error_mgr errors = {0};
    errors.error_exit = invalid;
    errors.emit_message = diagnostic;
    errors.reset_error_mgr = reset_error;
    struct jpeg_source_mgr source = {
        .next_input_byte = r->input, .bytes_in_buffer = r->length,
        .init_source = input_noop, .fill_input_buffer = input_end,
        .skip_input_data = input_skip, .resync_to_restart = jpeg_resync_to_restart,
        .term_source = input_noop,
    };
    if (k64_jpeg_setjmp(arena->jump))
        return arena->allocation_failed ? 2 : 1;
    decoder.client_data = arena;
    decoder.err = &errors;
    jpeg_create_decompress(&decoder);
    decoder.src = &source;
    if (jpeg_read_header(&decoder, TRUE) != JPEG_HEADER_OK)
        return 1;
    unsigned width = decoder.image_width, height = decoder.image_height;
    unsigned channels = decoder.num_components == 1 ? 1 : 3;
    unsigned offset = channels == 1 ? 1068 : 44;
    size_t size = (size_t)width * height * channels;
    if (!width || !height || size > JPEG_HEAP_LIMIT - offset)
        return 1;
    decoder.out_color_space = channels == 1 ? JCS_GRAYSCALE :
                              decoder.num_components == 4 ? JCS_CMYK : JCS_RGB;
    if (!jpeg_start_decompress(&decoder) || decoder.output_width != width ||
        decoder.output_height != height)
        return 1;
    unsigned components = decoder.output_components;
    if (components != channels && !(components == 4 && channels == 3))
        return 1;
    unsigned char *row = arena_alloc((j_common_ptr)&decoder, width * components);
    if (!row)
        return 2;
    long output = process_call(48, offset + size);
    if (output <= 0)
        return 2;
    arena->output = (unsigned char *)output;
    RawHeader *raw = (RawHeader *)output;
    raw->magic = 0x20574152;
    raw->width = width;
    raw->height = height;
    raw->bits = channels * 8;
    raw->depth = 8;
    raw->channels = channels;
    raw->palette_offset = channels == 1 ? 44 : 0;
    raw->palette_size = offset - 44;
    raw->pixels_offset = offset;
    raw->pixels_size = size;
    raw->transparency_offset = raw->transparency_size = 0;
    if (channels == 1) {
        unsigned *palette = (unsigned *)(raw + 1);
        for (unsigned i = 0; i < 256; ++i)
            palette[i] = i * 0x010101;
    }
    unsigned char *dest = arena->output + offset;
    for (unsigned y = 0; y < height; ++y) {
        if (jpeg_read_scanlines(&decoder, &row, 1) != 1)
            return 1;
        if (channels == 1) {
            memcpy(dest, row, width);
            dest += width;
            continue;
        }
        for (unsigned x = 0; x < width; ++x) {
            const unsigned char *p = row + x * components;
            unsigned rgb = components == 4 ? cmyk_to_rgb(p, decoder.saw_Adobe_marker) :
                           (p[0] << 16) | (p[1] << 8) | p[2];
            *dest++ = rgb;
            *dest++ = rgb >> 8;
            *dest++ = rgb >> 16;
        }
    }
    if (!jpeg_finish_decompress(&decoder))
        return 1;
    jpeg_destroy_decompress(&decoder);
    return 0;
}

int START(Request *r)
{
    if (Check_Header(r))
        return 1;
    struct jpeg_arena arena = {0};
    r->status = decode_raw(r, &arena);
    while (arena.blocks) {
        unsigned char *next = *(unsigned char **)arena.blocks;
        process_call(49, (long)arena.blocks);
        arena.blocks = next;
    }
    if (!r->status)
        r->raw = arena.output;
    else if (arena.output)
        process_call(49, (long)arena.output);
    return r->status;
}
