/*
 * file.h - Source file loading, buffering, and position tracking.
 *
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

#ifndef CCC_FILE_H
#define CCC_FILE_H

#include <stddef.h>

struct ccc_file {
    char *name;
    char *data;
    size_t size;
};

struct ccc_file *ccc_file_read(const char *name);
void ccc_file_erase(struct ccc_file *file);

#endif /* CCC_FILE_H */