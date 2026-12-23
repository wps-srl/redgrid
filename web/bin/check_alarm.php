<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Notifies the new events by e-mail and SMS. Run it every minute: php check_alarm.php
 */

require_once __DIR__ . "/../server/db_connection.php";
require_once __DIR__ . "/../server/mailer.php";

/**
 * Sends an SMS through the HTTP service in store/smsConfig.ini. Returns "" or an error.
 * The service must accept the parameters of the Skebby gateway used by the first versions.
 */
function send_sms($to, $text)
{
	$config = @parse_ini_file(__DIR__ . "/../store/smsConfig.ini", false, INI_SCANNER_RAW);
	if (!$config || empty($config["URL"]))
		return "URL is missing in store/smsConfig.ini";

	$answer = @file_get_contents($config["URL"], false, stream_context_create(array("http" => array(
		"method" => "POST",
		"timeout" => 15,
		"header" => "Content-Type: application/x-www-form-urlencoded",
		"content" => http_build_query(array(
			"method" => "send_sms_classic",
			"username" => $config["USERNAME"],
			"password" => $config["PASSWORD"],
			"recipients" => array($to),
			"text" => $text,
			"sender_string" => "redGrid"))))));
	parse_str((string) $answer, $fields);
	return isset($fields["status"]) && $fields["status"] === "success" ? "" : "the service refused the message";
}

/** Records in the events what happened to a notification. */
function record($kind, $to, $text, $error)
{
	global $conn;
	$message = mb_substr($kind . " '" . $text . "' " . ($error === "" ? "successfully sent to " : "not sent to ") . $to, 0, 500);
	if ($error !== "")
		error_log("redGrid notification: " . $error);
	mysqli_query($conn, "insert into events (event_type,content,inserted_at,id_rule,state,sent) values ('info','"
		. db_escape($message) . "',now(),-1,'off','yes')");
}

$events = mysqli_query($conn, "select e.event_id, e.id_rule, e.content, e.inserted_at, n.name as node
	from events e join rules a on e.id_rule=a.id left join nodes n on a.ref_node=n.node_id where e.sent='no'");

while ($event = mysqli_fetch_assoc($events)) {
	// marked first: a problem here must not send the same message every minute
	mysqli_query($conn, "update events set sent='yes' where event_id=" . db_number($event["event_id"]));

	$users = mysqli_query($conn, "select email, telNumber, ea.sentToEmail, ea.sentToSms
		from event_users ev join event_user_rules ea on ev.ideventsUsers=ea.ideventsUsers
		where ea.idRule=" . db_number($event["id_rule"]) . " and status='active'
		and curtime() between sAvailability and eAvailability and dayWeek like '%" . date("D") . "%'");

	while ($user = mysqli_fetch_assoc($users)) {
		if ($user["sentToEmail"] == "1") {
			$text = "Node: " . $event["node"] . "\r\nText: " . $event["content"] . "\r\nTime: " . $event["inserted_at"];
			record("Email", $user["email"], $event["content"], send_mail($user["email"], "redGrid Warning", $text));
		}
		if ($user["sentToSms"] == "1") {
			$text = $event["inserted_at"] . " - " . $event["node"] . " : " . $event["content"];
			record("Sms", $user["telNumber"], $event["content"], send_sms($user["telNumber"], $text));
		}
	}
}
?>
