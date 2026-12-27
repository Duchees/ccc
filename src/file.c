/*
 * This file is a part of CCC project.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Duchees <247643257+Duchees@users.noreply.github.com>
 *
 * CCC is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * CCC is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with CCC. If not, see <https://www.gnu.org/licenses/.
 */

#include "file.h"
#include "status.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CCC_MIN_BUF_SIZE ((size_t)4096)
#define CCC_MAX_SIZE ((size_t)-1)

static enum ccc_status
read_all_bytes(FILE *file, char **out_buf, size_t *out_size) {
    char *buf;
    char *tmp;
    size_t buf_cap = CCC_MIN_BUF_SIZE;
    size_t new_buf_cap = 0;
    size_t buf_len = 0;
    size_t nread = 0;

    assert((file != NULL) && (out_buf != NULL) && (out_size != NULL));

    buf = malloc(buf_cap);
    if (!buf) {
        return CCC_OUT_OF_MEMORY;
    }

    while ((nread = fread(buf + buf_len, 1, buf_cap - buf_len, file)) > 0) {
        buf_len += nread;

        if (buf_len + 1 >= buf_cap) {
            if (buf_cap > CCC_MAX_SIZE / 2) {
                free(buf);
                return CCC_BUFFER_OVERFLOW;
            }

            new_buf_cap = buf_cap * 2;

            tmp = realloc(buf, new_buf_cap);
            if (!tmp) {
                free(buf);
                return CCC_OUT_OF_MEMORY;
            }

            buf = tmp;
            buf_cap = new_buf_cap;
        }
    }

    if (ferror(file)) {
        free(buf);
        return CCC_READ_ERROR;
    }

    buf[buf_len] = '\0';
    *out_buf = buf;
    *out_size = buf_len;

    return CCC_SUCCESS;
}

struct ccc_file *ccc_file_read(const char *name) {
    struct ccc_file *file;
    FILE *fp;
    size_t path_len;
    enum ccc_status status;
    int err = 0;

    assert(name != NULL);

    path_len = strlen(name);

    fp = fopen(name, "rb");
    if (!fp) {
        fprintf(stderr, "ccc: %s: %s\n", name, strerror(errno));
        return NULL;
    }

    file = malloc(sizeof(*file));
    if (!file) {
        fclose(fp);
        fprintf(stderr, "ccc: %s: Out of memory\n", name);
        return NULL;
    }

    file->name = malloc(path_len + 1);
    if (!file->name) {
        fclose(fp);
        free(file);
        fprintf(stderr, "ccc: %s: Out of memory\n", name);
        return NULL;
    }

    memcpy(file->name, name, path_len + 1);

    status = read_all_bytes(fp, &file->data, &file->size);
    fclose(fp);

    switch (status) {
    case CCC_SUCCESS:
        break;

    case CCC_OUT_OF_MEMORY:
        fprintf(stderr, "ccc: %s: Out of memory\n", name);
        err = 1;
        break;

    case CCC_BUFFER_OVERFLOW:
        fprintf(stderr, "ccc: %s: File too large to fit in memory\n", name);
        err = 1;
        break;

    case CCC_READ_ERROR:
        fprintf(stderr, "ccc: %s: Read error\n", name);
        err = 1;
        break;

    default:
        fprintf(stderr, "ccc: %s: Unknown error\n", name);
        err = 1;
        break;
    }

    if (err) {
        free(file->name);
        free(file);
        return NULL;
    }

    return file;
}

void ccc_file_erase(struct ccc_file *file) {
    if (!file) {
        return;
    }

    free(file->name);
    free(file->data);
    free(file);
}