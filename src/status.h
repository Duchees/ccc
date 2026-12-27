/*
 * status.h - Return status codes and error-handling definitions.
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

#ifndef CCC_STATUS_H
#define CCC_STATUS_H

enum ccc_status {
    CCC_SUCCESS = 0,
    CCC_FAILURE = 1,
    CCC_OUT_OF_MEMORY = 2,
    CCC_BUFFER_OVERFLOW = 3,
    CCC_READ_ERROR = 4
};

#endif /* CCC_STATUS_H */