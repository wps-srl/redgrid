<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";
	require_administrator();
			include("../server/query_addRules.php");
			include("../server/query_rules.php");
	
			/////////////////////////////////////////////////////////////////////
			// Creates or edits a command in the rules database table
			/////////////////////////////////////////////////////////////////////
			
		
			$name=$_GET["name"];
			$nodeId=$_GET["nodeId"];
			$type=$_GET["type"];
			$string=$_GET["string"];
			$userString=$_GET["userString"];
			$alarmString=$_GET["alarm"];
			$alarmClearedString=$_GET["alarmCleared"];
			$id=$_GET["id"];
			$hold=$_GET["hold"];
			$holdActuation=$_GET["holdActuation"];
			$id_dest=$_GET["id_dest"];
		
			//test data
			/*
			$name='QQQzionamento testValue';
			$nodeId='nodeQQ testValue';
			$type='testQQ';
			$string='testValue stringQQ';
			$userString='testValue userStringQQ';
			$alarmString='testAlarm';
			$alarmClearedString='alarm cleared';
			$id=304;
			*/
			
			//if(isset($_GET["id"]))
			if(isset($id))
			{
				// an edit is being performed
				
				// edits a command
				editCommand($id,$nodeId,$type,$string,$userString,$name,$alarmString,$alarmClearedString,$hold,$holdActuation,$id_dest);
				
				
			}
			else
			{
				// an insert is being performed
				
				//inserts a rule in the database
				createString($nodeId,$type,$string,$userString,$name,$alarmString,$alarmClearedString,$hold,$holdActuation,$id_dest);
			}

			
	
	?>						