<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

	require_once __DIR__ . "/../server/db_connection.php";
	require_once __DIR__ . "/../server/rule_refs.php";
	require_administrator();

	$id=$_GET["id"];
	$id_dest=$_GET["id_dest"];
	$module=$_GET["module"];
	$name=$_GET["name"];
	$from=$_GET["from"];
	$to=$_GET["to"];
	$days=$_GET["days"];
	$action=$_GET["action"];
	$text=$_GET["text"];
	$backText=$_GET["backText"];
	$conds=$_GET["conds"];
	$start=$_GET["start"];
	$end=$_GET["end"];
	$type=$_GET["type"];
	$ref=$_GET["ref"];
	$outsecs=$_GET["outsecs"];
	$secs=$_GET["secs"];

	// the values become lines of the configuration file of a gateway
	foreach ($_GET as $value)
		if (!is_string($value) || preg_match('/[\r\n]/', $value))
			exit("Invalid value");
	if (!preg_match('/^[A-Za-z0-9]+$/', $id_dest))
		exit("Invalid node");


	$dateVal=$from."|".$to;
	$timeVal=$start."|".$end;

	if($ref=="")
		$ref=$id_dest;
	$refPorts=rule_references($conds, $ref)[1];

	if($id==0){
		$query="select * from rules where name='".db_escape($name)."' and module='".db_escape($module)."'";
		$result = mysqli_query($conn,$query)or die ('query1 failed');
		if(mysqli_num_rows($result)>0)
			echo "Program name already exists";
		else {

			$query="insert into rules (name,nodeId,type,sec,out_sec,id_dest,module,actionString,conditionString,dateVal,timeVal,dayVal,alarm,alarmCleared,ref_node,ref_ports)
			values
			('".db_escape($name)."','".db_escape($id_dest)."','".db_escape($type)."',".db_number($secs).",".db_number($outsecs).",'".db_escape($id_dest)."','".db_escape($module)."','".db_escape($action)."','".db_escape($conds)."','".db_escape($dateVal)."','".db_escape($timeVal)."','".db_escape($days)."','".db_escape($text)."','".db_escape($backText)."','".db_escape($ref)."','".db_escape($refPorts)."')";
		
			$result = mysqli_query($conn,$query)or die ('query1 failed');

			genFile();
			echo 'ok';
		}
	}else
	    {
		$query="update rules set name='".db_escape($name)."', nodeId='".db_escape($id_dest)."', id_dest='".db_escape($id_dest)."', actionString='".db_escape($action)."', conditionString='".db_escape($conds)."', dateVal='".db_escape($dateVal)."', timeVal='".db_escape($timeVal)."', 
			 dayVal='".db_escape($days)."', alarm='".db_escape($text)."', alarmCleared='".db_escape($backText)."', ref_node='".db_escape($ref)."', ref_ports='".db_escape($refPorts)."', sec=".db_number($secs).", out_sec=".db_number($outsecs)." where id=".db_number($id);
		
		$result = mysqli_query($conn,$query)or die ('query1 failed');

		genFile();
		echo 'ok';


	    }
	
	//$res = mysqli_fetch_array($result);

	function genFile(){
		global $conn;
		$id=$_GET["id"];
		$id_dest=$_GET["id_dest"];
		$module=$_GET["module"];
		$name=$_GET["name"];
		$from=$_GET["from"];
		$to=$_GET["to"];
		$days=$_GET["days"];
		$action=$_GET["action"];
		$text=$_GET["text"];
		$backText=$_GET["backText"];
		$conds=$_GET["conds"];
		$start=$_GET["start"];
		$end=$_GET["end"];
		$type=$_GET["type"];
		$ref=$_GET["ref"];
		$outsecs=$_GET["outsecs"];
		$secs=$_GET["secs"];

		$query="select * from rules where name='".db_escape($name)."' and module='".db_escape($module)."'";
		
		$result = mysqli_query($conn,$query)or die ('query1 failed');
		$rowData = mysqli_fetch_array($result);
		$fileName="../store/rules/C_RULE_".$rowData["id_dest"]."_".$rowData["id"].".ini";
		$portServer = fgets(fopen("../bin/serverAddress.txt", 'r'));
		$server=(string) parse_url(redgrid_config("url"), PHP_URL_HOST);
		//GLOBAL
		file_put_contents($fileName,"[GLOBAL]\n");
		file_put_contents($fileName,"DEBUG=0\n",FILE_APPEND);
		file_put_contents($fileName,"THREAD_SLEEP=1\n",FILE_APPEND);
		file_put_contents($fileName,"N_RULES=1\n",FILE_APPEND);
		file_put_contents($fileName,"N_READS=1\n",FILE_APPEND);
		file_put_contents($fileName,"IP_SERVER=".$server."\n",FILE_APPEND);
		file_put_contents($fileName,"PORT_SERVER=".$portServer,FILE_APPEND);
		file_put_contents($fileName,"ID_NODE=".$rowData["id_dest"]."\n",FILE_APPEND);
		file_put_contents($fileName,"DB_PATH=/opt/redGrid/store/sqlite/node_db\n",FILE_APPEND);
		file_put_contents($fileName,"READ_TIME=20\n",FILE_APPEND);
		file_put_contents($fileName,"SEND_TIME=60\n\n",FILE_APPEND);

		//SOCKETS
		file_put_contents($fileName,"[ANADIGSOCKET]\n",FILE_APPEND);
		file_put_contents($fileName,"IP=127.0.0.1\n",FILE_APPEND);
		file_put_contents($fileName,"PORT=5000\n\n",FILE_APPEND);
		file_put_contents($fileName,"[MODBUSSOCKET_RTU]\n",FILE_APPEND);
		file_put_contents($fileName,"IP=127.0.0.1\n",FILE_APPEND);
		file_put_contents($fileName,"PORT=5004\n\n",FILE_APPEND);
		file_put_contents($fileName,"[MODBUSSOCKET_TCP]\n",FILE_APPEND);
		file_put_contents($fileName,"IP=127.0.0.1\n",FILE_APPEND);
		file_put_contents($fileName,"PORT=5005\n\n",FILE_APPEND);
		file_put_contents($fileName,"[VIDEOSOCKET]\n",FILE_APPEND);
		file_put_contents($fileName,"IP=127.0.0.1\n",FILE_APPEND);
		file_put_contents($fileName,"PORT=5003\n\n",FILE_APPEND);
		file_put_contents($fileName,"[METERSOCKET]\n",FILE_APPEND);
		file_put_contents($fileName,"IP=127.0.0.1\n",FILE_APPEND);
		file_put_contents($fileName,"PORT=5008\n\n",FILE_APPEND);

		$condArray=explode(";",$conds);
		$actionArray=explode(";",$action);
		
		//RULE
		file_put_contents($fileName,"[RULE1]\n",FILE_APPEND);
		file_put_contents($fileName,"TYPE=".$type."\n",FILE_APPEND);
		file_put_contents($fileName,"AND_OPS=".(count($condArray)-1)."\n",FILE_APPEND);
		file_put_contents($fileName,"OUT_OPS=".(count($actionArray)-1)."\n",FILE_APPEND);
		
		if(count($condArray)>1){
			for($i=1;$i<count($condArray);$i++){
				$conVal=$condArray[$i-1];
				$con=explode("|",$conVal);
				$val=str_replace(",",".",$con[3]);
				file_put_contents($fileName,"NODE".$i."=".$con[0]."\n",FILE_APPEND);
				file_put_contents($fileName,"PORT".$i."=".$con[1]."\n",FILE_APPEND);
				file_put_contents($fileName,"OP".$i."=".$con[2]."\n",FILE_APPEND);
				file_put_contents($fileName,"VAL".$i."=".$val."\n",FILE_APPEND);
				file_put_contents($fileName,"TOLL".$i."=\n",FILE_APPEND);		
			}
		}else{
				file_put_contents($fileName,"NODE1=\n",FILE_APPEND);
				file_put_contents($fileName,"PORT1=\n",FILE_APPEND);
				file_put_contents($fileName,"OP1=\n",FILE_APPEND);
				file_put_contents($fileName,"VAL1=\n",FILE_APPEND);
				file_put_contents($fileName,"TOLL1=\n",FILE_APPEND);

		}


		file_put_contents($fileName,"SEC=".$secs."\n",FILE_APPEND);


		if(count($actionArray)>1){
			for($i=1;$i<count($actionArray);$i++){
				$act=explode("|",$actionArray[$i-1]);
				$val=str_replace(",",".",$act[3]);
				file_put_contents($fileName,"DRIVER_NODE".$i."=".$act[0]."\n",FILE_APPEND);
				file_put_contents($fileName,"DRIVER_PORT".$i."=".$act[1]."\n",FILE_APPEND);
				file_put_contents($fileName,"FUN_DRIVER".$i."=".$act[2]."\n",FILE_APPEND);
				file_put_contents($fileName,"OUT_VAL".$i."=".$val."\n",FILE_APPEND);
				file_put_contents($fileName,"OUT_ZERO_VAL".$i."=0\n",FILE_APPEND);		
			}	
		}else{
				file_put_contents($fileName,"DRIVER_NODE1=\n",FILE_APPEND);
				file_put_contents($fileName,"DRIVER_PORT1=\n",FILE_APPEND);
				file_put_contents($fileName,"FUN_DRIVER1=\n",FILE_APPEND);
				file_put_contents($fileName,"OUT_VAL1=\n",FILE_APPEND);
				file_put_contents($fileName,"OUT_ZERO_VAL1=\n",FILE_APPEND);
		}

		file_put_contents($fileName,"OUT_SEC=".$outsecs."\n",FILE_APPEND);

		$fromdate=str_replace("-","/",$from);	
		$todate=str_replace("-","/",$to);

		file_put_contents($fileName,"FROMTIME=".$start."\n",FILE_APPEND);
		file_put_contents($fileName,"TOTIME=".$end."\n",FILE_APPEND);
		file_put_contents($fileName,"DAY=".$days."\n",FILE_APPEND);
		file_put_contents($fileName,"FROMDATE=".$fromdate."\n",FILE_APPEND);
		file_put_contents($fileName,"TODATE=".$todate."\n",FILE_APPEND);
		file_put_contents($fileName,"ALARM_TEXT=".$text."\n",FILE_APPEND);
		file_put_contents($fileName,"ALARM_BACK_TEXT=".$backText."\n",FILE_APPEND);
		file_put_contents($fileName,"TO=\n",FILE_APPEND);
		file_put_contents($fileName,"ALARM_REF=".$rowData["ref_node"]."\n",FILE_APPEND);
		file_put_contents($fileName,"ID_RULE=".$rowData["id"]."\n",FILE_APPEND);
			
	
	

		

	}

?>