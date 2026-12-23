<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Marks every event as finished: php reset_events.php
 */

require_once __DIR__ . "/../server/db_connection.php";

mysqli_query($conn, "update events set state='off'");
?>
