<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Sends the e-mails, with the account written in store/mailConfig.ini.
 */

require_once __DIR__ . "/PHPMailer/Exception.php";
require_once __DIR__ . "/PHPMailer/PHPMailer.php";
require_once __DIR__ . "/PHPMailer/SMTP.php";

/**
 * Sends a plain text e-mail. Returns "" or the error message.
 * PORT is optional (default 587); ENCRYPTION can be tls (default), ssl or none.
 */
function send_mail($to, $subject, $text)
{
	$config = @parse_ini_file(__DIR__ . "/../store/mailConfig.ini", false, INI_SCANNER_RAW);
	if (!$config)
		return "store/mailConfig.ini is missing or not valid";

	$encryption = isset($config["ENCRYPTION"]) ? $config["ENCRYPTION"] : "tls";
	$mail = new PHPMailer\PHPMailer\PHPMailer(true);
	try {
		$mail->isSMTP();
		$mail->CharSet = "UTF-8";
		$mail->Timeout = 15;
		$mail->Host = $config["HOST"];
		$mail->Port = isset($config["PORT"]) ? (int) $config["PORT"] : 587;
		$mail->SMTPSecure = $encryption === "none" ? "" : $encryption;
		$mail->SMTPAutoTLS = $encryption !== "none";
		$mail->SMTPAuth = $config["PASSWORD"] !== "";
		$mail->Username = $config["USERNAME"];
		$mail->Password = $config["PASSWORD"];
		$mail->setFrom($config["USERNAME"], "redGrid");
		$mail->addAddress($to);
		$mail->Subject = $subject;
		$mail->Body = $text;
		$mail->send();
		return "";
	} catch (Exception $e) {
		return $mail->ErrorInfo !== "" ? $mail->ErrorInfo : $e->getMessage();
	}
}
?>
