<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */


require_once __DIR__ . "/db_connection.php";
require_once __DIR__ . "/rule_refs.php";


	if(isset($_GET["fun"]))
	{

		$function=$_GET["fun"];
		switch($function)
		{
			case 1:
					
					fillTable();
		
			break;
			
			case 2:
			
					$id=$_GET["id"];
					deleteCommand($id);
		
			break;
			
			case 3:
						
					$id=$_GET["id"];
					//echo $id;
					$nodeId=$_GET["nodeId"];
					//echo $nodeId;
					$kind=$_GET["type"];
					$resultString=$_GET["str"];
					$userRuleString=$_GET["strUser"];
					$name=$_GET["name"];
					$alarm=$_GET["alarm"];
				    $alarmCleared=$_GET["alarmCleared"];
					$hold=$_GET["hold"];
				    $holdActuation=$_GET["holdActuation"];
					$idDest=$_GET["idDest"];
					editCommand($id,$nodeId,$kind,$resultString,$userRuleString,$name,$alarm,$alarmCleared,$hold,$holdActuation,$idDest);
				
		    break;
		}
			
			
	}
		

	function fillTable()
	{
	
		global $conn;
		$query1="SELECT id,name,nodeId,type,string,userString,alarm,alarmCleared,sec,out_sec,id_dest  FROM rules";
		$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
		$num=mysqli_num_rows($ris1);
		
		$resultString='<table id="commandsTable" class="table table-bordered table-hover dataTable" role="grid" aria-describedby="signalsTable_info">';
		$resultString.='<thead><tr><th>ID:</th><th>Name:</th><th>Rule:</th><th>Action:</th></tr>';
		$resultString.='</thead>';
		$resultString.='<tbody>';
		
		
		while($rowData1=fetch_html($ris1))
		{
			
			$idDest=$rowData1['id_dest'];
			
			$query2="select kind,node_id,name FROM nodes where node_id='".db_escape($idDest)."'";
			$ris2=mysqli_query($conn,$query2) or die (mysqli_error($conn));
			$rowData2=fetch_html($ris2);
			
			$typeDest=$rowData2['kind'];
			
			$nodeName=$rowData2['name'];
			$id=$rowData1['id'];
			$name=$rowData1['name'];
			$nodeId=$rowData1['nodeId'];
			$type=$rowData1['type'];
			$string=$rowData1['string'];
			//echo $string."<br><br>";
			$userString=$rowData1['userString'];
			$alarmString=$rowData1['alarm'];
			$alarmClearedString=$rowData1['alarmCleared'];
			
			$hold=$rowData1['sec'];
			$holdActuation=$rowData1['out_sec'];
			
			// build the string in a format that makes it easy to extract the information
			$userString2=$string;
			$userTest=$string;
			
			//*  c_ aaa:gt:0 *  w_aaa@aa.it
			$temp=explode("*",$string);

			
			$validity="";
			$conditions="";
			$actuation="*";
			$alarm="";
	
			
			$num=count($temp);
			for($i=0;$i<$num;$i++)
			{
				//echo $temp[$i]."<br>";
				//echo $i;
				$subString=substr($temp[$i], 0 , 2);
				
				switch ($subString) 
				{
					case "t_":
						
						$validity=$temp[$i];
						$validity=str_replace("t_", "", "$validity");
						
						
					break;
					
					case "c_":
						
						$conditions=$temp[$i];
						$conditions=str_replace("C_", "", "$conditions");
						
					break;
					
					case "a_":
						
						$actuation=$temp[$i];
						$actuation=str_replace("a_", "@then@", "$actuation");
						
						
					break;
					
					case "w_":
						
						$alarm=$temp[$i];
						$alarm=str_replace("w_", "", "$alarm");
						
					break;
					
				}
				
			}
			
			//echo $actuation."<br>";
     		
			if($actuation=="*")			
			{
				$userString2=$temp[1].'@then@';
				//echo "here <br>";
			}
			else
			{
			    $userString2=$temp[1].$temp[2];
				$userString2=str_replace("a_", "@then@", "$userString2");
		
			}
		
			
			$userString2=str_replace("c_", "", "$userString2");
			
			
			$userString2 = str_replace("=", "@then@", "$userString2");
			$userString2 = str_replace("&", "£", "$userString2");
			$userString2 = str_replace("ne", "≠", "$userString2");
			$userString2 = str_replace("lq", "≤", "$userString2");
			$userString2 = str_replace("gq", "≥", "$userString2");
			$userString2 = str_replace("lt", "<", "$userString2");
			$userString2 = str_replace("gt", ">", "$userString2");
			$userString2 = str_replace("eq", "=", "$userString2");
	

			
			$userString = str_replace("ne", "≠", "$userString");
			$userString = str_replace("lq", "≤", "$userString");
			$userString = str_replace("gq", "≥", "$userString");
			$userString = str_replace("lt", "<", "$userString");
			$userString = str_replace("gt", ">", "$userString");
			$userString = str_replace("eq", "=", "$userString");
			
			//From 01:02 to 02:03 on: 1,2,3 If: nodeAAA > 76 and nodeCCC ≥ 72 and nodeAAA > 0 and nodeAAA < 0 then: nodeBBB = 51 ALARM ( aa@aa)
		
		
			// replace the numbers of the days of the week with their short names
			if($validity!="")
			{
				$var1=explode("<b>If",$userString);
				$beforeIf=$var1[0];
				$var2=explode("<b>on:</b>",$beforeIf);
				$dayList= $var2[1];
				$dayList = str_replace("0", "Sun", "$dayList");
				$dayList = str_replace("1", "Mon", "$dayList");
				$dayList = str_replace("2", "Tue", "$dayList");
				$dayList = str_replace("3", "Wed", "$dayList");
				$dayList = str_replace("4", "Thu", "$dayList");
				$dayList = str_replace("5", "Fri", "$dayList");
				$dayList = str_replace("6", "Sat", "$dayList");
				
				
				$userString=$var2[0]."<b>on:</b>".$dayList."<b>If".$var1[1];
			}
						

			$resultString.='<tr>';
			$resultString.='<td>';
			$resultString.=$id;
			$resultString.='</td>';
			$resultString.='<td>';
			$resultString.=$name;
			$resultString.='</td>';
			$resultString.='<td>';
			$resultString.=$userString;
			$resultString.='</td>';
			$resultString.='<td>';
			$resultString.='<center><a href="javascript:deleteRule('.$id.');" class="btn btn-group btn-default"><i class="fa fa-trash "></i></a> <a href="addRules.php?resultString='.$userString2.'&idAtt='.$nodeId.'&commandName='.$name.'&commandId='.$id.'&validity='.$validity.'&alarm='.$alarm.'&alarmString='.$alarmString.'&alarmClearedString='.$alarmClearedString.'&holdField='.$hold.'&holdActuationField='.$holdActuation.'&kind='.$typeDest.'&videoNodeId='.$idDest.'&copy=no&name='.$nodeName.'" class="btn btn-group btn-default"><i class="fa fa-pencil "></i></a> <a href="addRules.php?resultString='.$userString2.'&idAtt='.$nodeId.'&commandName='.$name.'&commandId='.$id.'&validity='.$validity.'&alarm='.$alarm.'&alarmString='.$alarmString.'&alarmClearedString='.$alarmClearedString.'&holdField='.$hold.'&holdActuationField='.$holdActuation.'&kind='.$typeDest.'&videoNodeId='.$idDest.'&copy=si&name='.$nodeName.'" class="btn btn-group btn-default"><i class="fa fa-copy "></i></a></center>';

			$resultString.='</td>';
			$resultString.='</tr>';
			
		
	
		}
		
		$resultString.='</tbody></table>';
						
		
		echo $resultString;

	}
	
	function deleteCommand($id)
	{
		require_administrator();
	
		global $conn;
		//store in a variable the id of the actuator whose command is being deleted
		$query="select id,id_dest from rules where id='".db_escape($id)."'";
		$ris=mysqli_query($conn,$query) or die (mysqli_error($conn));
		$rowData=fetch_html($ris);

		$nodeId=$rowData['id_dest'];

		//delete the row from rules
		$query1="DELETE FROM rules WHERE rules.id='".db_escape($id)."'";
		$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
		
		//create a new row in actions, stating that a command was deleted
		// the id is the one of the rule: a newer action takes the place of one not yet sent
			$query1="REPLACE INTO actions VALUE(".db_number($id).",'','".db_escape($nodeId)."','deleteAction','','','','','')";
		$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
		

		
	}

	function editCommand($id,$nodeId,$kind,$resultString,$userRuleString,$name,$alarm,$alarmCleared,$hold,$holdActuation,$idDest)
	{
		require_administrator();
	
			global $conn;
			//echo $resultString;
			
			$s = str_replace('%','&', $resultString);
			
			//delete the given row
			$query1="DELETE FROM rules WHERE rules.id='".db_escape($id)."'";
			$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
		
			//create it again with the new values
			//,"'.$alarm.'","'.$alarmCleared.'"
	list($refNode, $refPorts) = rule_references($s);
			$query='INSERT INTO rules (nodeId,name,type,string,userString,alarm,alarmCleared,sec,out_sec,id_dest,ref_node,ref_ports) VALUES ("'.db_escape($nodeId).'","'.db_escape($name).'","'.db_escape($kind).'","'.db_escape($s).'","'.db_escape($userRuleString).'","'.db_escape($alarm).'","'.db_escape($alarmCleared).'","'.db_escape($hold).'","'.db_escape($holdActuation).'","'.db_escape($idDest).'","'.db_escape($refNode).'","'.db_escape($refPorts).'")';
			$ris=mysqli_query($conn,$query) or die (mysqli_error($conn));
			
			//get its id
			$query1='SELECT MAX(id) as id FROM rules';
			$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$rowData1=fetch_html($ris1);
			$newId=$rowData1['id'];
			
			
			//create a new row in actions, stating that a command was deleted
			// the id is the one of the rule: a newer action takes the place of one not yet sent
			$query1="REPLACE INTO actions VALUE(".db_number($id).",'','".db_escape($idDest)."','deleteAction','','','','','')";
			$ris1=mysqli_query($conn,$query1) or die ('query failed'.mysqli_error($conn));
			
			
			//create the edited command in actions
			// the id is the one of the rule: a newer action takes the place of one not yet sent
			$query='REPLACE INTO actions (id,nodeId,name,type,string,alarm,alarmCleared,sec,out_sec) VALUES ("'.db_escape($newId).'","'.db_escape($idDest).'","'.db_escape($name).'","'.db_escape($kind).'","'.db_escape($s).'","'.db_escape($alarm).'","'.db_escape($alarmCleared).'","'.db_escape($hold).'","'.db_escape($holdActuation).'")';
			$ris=mysqli_query($conn,$query) or die ('query2 failed'.mysqli_error($conn));
			
	}


?>