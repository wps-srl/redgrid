<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

define("REDGRID_PUBLIC", true);
require_once __DIR__ . "/auth.php";

$_SESSION = array();
session_destroy();
header('Location: ../login.html');
?>
