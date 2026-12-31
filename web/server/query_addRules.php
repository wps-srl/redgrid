<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/* 
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
require_once __DIR__ . "/db_connection.php";
require_once __DIR__ . "/rule_refs.php";

if(isset($_GET["fun"]))
{

	$function=$_GET["fun"];

	
	switch($function)
	{
		case 1:
				
				nonActuatorNodes();
			
		break;
		
		case 2:
				
				actuatorNodes();
			
		break;
		
		case 3:
				
				$id=$_GET["id"];
				//echo $id;
				$kind=$_GET["type"];
				$resultString=$_GET["str"];
				$userRuleString=$_GET["strUser"];
				$ruleName=$_GET["name"];
				
				$alarm=$_GET["alarm"];
				$alarmCleared=$_GET["alarmCleared"];
				
				$hold=$_GET["hold"];
				$holdActuation=$_GET["holdActuation"];
				
				$idDest=$_GET["idDest"];
				
				//inserts a rule in the database
				createString($id,$kind,$resultString,$userRuleString,$ruleName,$alarm,$alarmCleared,$hold,$holdActuation,$idDest);
			
		break;
		case 4:
					$nodeId=$_GET["nodeId"];
					$kind=$_GET["kind"];
					//echo "aaaaaa:".$actuatorId;
                    viewAll($nodeId,$kind);
		break;
        case 5:
					
					$actuatorId=" ";
                    viewActuator($actuatorId);
			
		break;
		case 6:
					// returns id, name and type for each node of the network and for the operators
                    names();
			
		break;
		case 7:
					// returns the list of operators
					$kind=$_GET["kind"];
                    viewFunction($kind);
			
		break;
		case 8:
					// fill l'overlay
					overlayTable();
			
		break;
	}
}


function overlayTable()
{
	global $conn;
	 $query1="SELECT name,email,kind from users";
	 $ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
	 $num=mysqli_num_rows($ris1);

	 $resultString='<table id="usersTable" class="table table-bordered table-hover dataTable" role="grid" aria-describedby="signalsTable_info">';
	 $resultString.='<thead><tr><th>Name:</th><th>Type:</th><th>E-mail:</th><th>Check:</th></tr>';
	 $resultString.='</thead>';
	 $resultString.='<tbody>';
	
	 if($num!=0)
	 {		
		
			while($rowData1=fetch_html($ris1))
			{
				
				$ruleName=$rowData1['name'];
				$email=$rowData1['email'];
				$kind=$rowData1['kind'];
				
				$resultString.='<tr>';
				$resultString.='<td>';
				$resultString.=$ruleName;
				$resultString.='</td>';
				$resultString.='<td>';
				$resultString.=$kind;
				$resultString.='</td>';
				$resultString.='<td>';
				$resultString.=$email;
				$resultString.='</td>';
				$resultString.='<td>';
				$resultString.='<center><input type="checkbox"  name="option" value="'.$email.'"/></center>';
				$resultString.='</td>';
				$resultString.='</tr>';
				

			}
	 }
	 $resultString.='</tbody></table>';
	 
	 echo $resultString;
						

}


function viewFunction($kind)
{
	global $conn;
	 if($kind==="aggregator")
		$query1="SELECT label,val,kind from functions";
	 else
		$query1="SELECT label,val,kind from functions where kind!='video'";

	
	 $ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
	 $num=mysqli_num_rows($ris1);
	 $resultString = "";
	 $resultString2 = "";
	 if($num!=0)
	 {
		 //return $num;
	  $i=1;
	  
	  while($rowData1=fetch_html($ris1))
	  {
		  
		  
		$j=0;
		
		//do
		//{
				
			$label=$rowData1['label'];
			$val=$rowData1['val'];
			$kind=$rowData1['kind'];


				if($kind=="actuation")
				{
						$resultString.='<div class="row" >';
						$resultString.='<div class="col-sm-12"><center><div name="'. $label.'-'.$val.'" id="Operator'.$i.'"';
						
						if($kind=="condition" || $kind=="video")
							$resultString.=' class="small-box bg-yellow-gradient ui-widget-content operators" ';
						else
						{
							if($kind=="actuation")
								$resultString.='class="small-box bg-green ui-widget-content actuatorOperator" ';
							else
								$resultString.=' class="small-box bg-yellow-gradient ui-widget-content operators actuatorOperator" ';
						}
							
						$resultString.=' style="padding:5px; width: 100px;" <center><h4>'.$label.'</h4></center></div></center>';
						$resultString.='</div></div>';
				}
				else
				{
						$resultString.='<div class="row" >';
						$resultString.='<div class="col-sm-12"><center><div name="'. $label.'-'.$val.'" id="Operator'.$i.'"';
						
						if($kind=="condition" || $kind=="video")
							$resultString.=' class="small-box bg-yellow-gradient ui-widget-content operators" ';
						else
						{
							if($kind=="actuation")
								$resultString.='class="small-box bg-green ui-widget-content actuatorOperator" ';
							else
								$resultString.=' class="small-box bg-yellow-gradient ui-widget-content operators actuatorOperator" ';
						}
							
						$resultString.=' style="padding:5px; width: 100px;" <center><h4>'.$label.'</h4></center></div></center>';
						$resultString.='</div></div>';
					
				}
				
				$j++;
				
		//} while( $rowData1=fetch_html($ris1) and $j<2);
			

		  
		$i++;
	  }
	  
	 }
	 // echo $resultString2."^".$resultString;
	 echo $resultString;
}



//returns the list of ids of all probes (output and input) and of the operators
function viewAll($nodeId,$kind)
{
	global $conn;
    $inputProbe = viewLightingFixture($nodeId,$kind);
    $outputProbe = viewActuator($nodeId,$kind);
    
    $all = $inputProbe."+".$outputProbe;
   
    echo $all;
}

function names()
{
		global $conn;
		$query1="SELECT node_id,name,kind from nodes";
		$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
		$num=mysqli_num_rows($ris1);
		$resultString='';
		if($num!=0)
		{

			$rowData1=fetch_html($ris1);
			$ruleName=$rowData1['name'];
			$id=$rowData1['node_id'];
			$kind=$rowData1['kind'];
			$resultString.=$ruleName.'#'.$id.'#'.$kind;

			  while($rowData1=fetch_html($ris1))
			  {
				$ruleName=$rowData1['name'];
				$id=$rowData1['node_id'];
				$kind=$rowData1['kind'];
				$resultString.='$'.$ruleName.'#'.$id.'#'.$kind;
			  }
			  
			  //echo $resultString;
		}
		
		$query1="SELECT label,val from functions";
		$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
		$num=mysqli_num_rows($ris1);
		$resultString2='';
		if($num!=0)
		{
			
			$rowData1=fetch_html($ris1);
			$label=$rowData1['label'];
			$val=$rowData1['val'];

			$resultString2.=$label.'^'.$val;

			while($rowData1=fetch_html($ris1))
			{
				$label=$rowData1['label'];
			    $val=$rowData1['val'];
				$resultString2.='$'.$label.'^'.$val;
			}
			
		}
		
		echo $resultString."@".$resultString2;
		 
}


//returns the ids of nodes that are neither actuators nor server
function nonActuatorNodes()
{

global $conn;
 $query1="SELECT node_id from nodes where kind != 'actuator' && kind != 'server'";
 $ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
 $num=mysqli_num_rows($ris1);

 if($num!=0)
 {

	$rowData1=fetch_html($ris1);
	$id=$rowData1['node_id'];
	$resultString11=$id;
 
	  while($rowData1=fetch_html($ris1))
	  {
	    $id=$rowData1['node_id'];
	    $resultString11.=',';
    	$resultString11.=$id;
	   
	  }
	  
	  echo $resultString11;
 }
 

}


function actuatorNodes()
{

global $conn;
 $query1="SELECT node_id from nodes where kind = 'actuator' or kind = 'sensor_actuator'";
 $ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
 $num=mysqli_num_rows($ris1);

 if($num!=0)
 {

	$rowData1=fetch_html($ris1);
	$id=$rowData1['node_id'];
	$resultString11=$id;
 
	  while($rowData1=fetch_html($ris1))
	  {
	    $id=$rowData1['node_id'];
	    $resultString11.=',';
    	$resultString11.=$id;
	   
	  }
	  
	  echo $resultString11;
 }
 

}


//creates the list of droppable simple nodes
function viewLightingFixture($nodeId,$kind)
{
	
	//$query1="SELECT name,node_id from nodes where node_id='".$nodeId."'";
	//$aggregator=0;
	
	global $conn;
	 if($kind==="node")
	 {
		 $query1="SELECT node_code, name, kind,port_name from probe where kind NOT LIKE 'output%' && node_code='".db_escape($nodeId)."'";
	 }
	 else
	 {
		$query1="SELECT node_code, name, kind,port_name from probe where kind NOT LIKE 'output%'";
		
	 }
	 
	 
	 $ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
	 $num=mysqli_num_rows($ris1);
	 $resultString = "";
	 if($num!=0)
	 {
			  
			while($rowData1=fetch_html($ris1))
			{
				$id=$rowData1['node_code'];
				//$name=$rowData1['name'];
				$type=$rowData1['kind'];
				$port_name=$rowData1['port_name'];
				$probeName=$rowData1['name'];
			   
				
				$query2="SELECT name,node_id from nodes where node_id='".db_escape($id)."'";
				
				$ris2=mysqli_query($conn,$query2) or die (mysqli_error($conn));
				$num=mysqli_num_rows($ris2);
				$rowData2=fetch_html($ris2);
				$name=$rowData2['name'];
				$childNodeId=$rowData2['node_id'];
				
				
				if($kind==="node")
				{

					$resultString.= '<center><div name="'.$name.'-'.$port_name.'" class="product-info small-box bg-aqua-gradient simpleNodes" style="padding:5px; width:200px;" id="divNode';
					$resultString.=$id.'-'.$port_name;
					$resultString.='"><center><h4>'.$probeName.'-'.$port_name;
					$resultString.='</h4></center></div> </center>';
					
				}
				else
				{
					// kind = aggregator
					
					// check whether it is a child of $nodeId
					//   - if so insert it in the result
					//   - otherwise do not insert it
					
					$query3="SELECT * from node_tree where parent_code='".db_escape($nodeId)."' && child_code='".db_escape($childNodeId)."'";
					$ris3=mysqli_query($conn,$query3) or die (mysqli_error($conn));
					$num=mysqli_num_rows($ris3);
					
					if($num!=0)
					{
						$resultString.= '<center><div name="'.$name.'-'.$port_name.'" class="product-info small-box bg-aqua-gradient simpleNodes" style="padding:5px; width:200px;" id="divNode';
						$resultString.=$id.'-'.$port_name;
						$resultString.='"><center><h4>'.'('.$name.') '.$probeName.'-'.$port_name;
						$resultString.='</h4></center></div> </center>';
					}
					
					// and the probe belongs directly to the actuator
					if($childNodeId==$nodeId)
					{
						
						$resultString.= '<center><div name="'.$name.'-'.$port_name.'" class="product-info small-box bg-aqua-gradient simpleNodes" style="padding:5px; width:200px;" id="divNode';
						$resultString.=$id.'-'.$port_name;
						$resultString.='"><center><h4>'.'('.$name.') '.$probeName.'-'.$port_name;
						$resultString.='</h4></center></div> </center>';
						
					}
					
					
					
				}
			
		   
			}
			
					
	}
	
	// add the video probes to the result		
			
	$query5="SELECT name,node_id from nodes where kind='nodeV'";
	$ris5=mysqli_query($conn,$query5) or die (mysqli_error($conn));
	$num5=mysqli_num_rows($ris5);
	//return "aaa: ".$num;
	
	//while($rowData5=fetch_html($ris5));
	for($i=0;$i<$num5;$i++)
	{
		$rowData5=fetch_html($ris5);
		$name=$rowData5['name'];
		$childNodeId=$rowData5['node_id'];
		//echo "aaa".$num5."<br>".$name."<br>";
		
		$query3="SELECT * from node_tree where parent_code='".db_escape($nodeId)."' && child_code='".db_escape($childNodeId)."'";
		$ris3=mysqli_query($conn,$query3) or die (mysqli_error($conn));
		$num=mysqli_num_rows($ris3);
		//return $num."<br>".$nodeId."<br>".$childNodeId;
		if($num!=0)
		{   
			//return "inserted";
			$resultString.= '<center><div name="'.$name.'-0" class="product-info small-box bg-aqua-gradient simpleNodes" style="padding:5px; width:200px;" id="divNode';
			$resultString.=$id.'-'.'0';
			$resultString.='"><center><h4>'.$name.'-'.'0';
			$resultString.='</h4></center></div> </center>';
		}
	}
	
	



	return $resultString;
}


function viewActuator($nodeId,$kind="")
{

	global $conn;
	  if($kind==="node")
	  {
		 $query1="SELECT node_code, name, kind,port_name from probe where kind LIKE 'output%' && node_code='".db_escape($nodeId)."'";
		
	  }
	  else
	  {
		$query1="SELECT node_code, name, kind,port_name from probe where kind LIKE 'output%'";
		
	  }
	 
	 $ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
	 $num=mysqli_num_rows($ris1);
	 $resultString = "";
	 if($num!=0)
	 {
			 //return $num;
			  while($rowData1=fetch_html($ris1))
			  {
				$id=$rowData1['node_code'];
				//$name=$rowData1['name'];
				$type=$rowData1['kind'];
				$port_name=$rowData1['port_name'];
				$probeName=$rowData1['name'];
				
				$query2="SELECT name,node_id from nodes where node_id='".db_escape($id)."'";
			 
				$ris2=mysqli_query($conn,$query2) or die (mysqli_error($conn));
				$num=mysqli_num_rows($ris2);
				$rowData2=fetch_html($ris2);
				$name=$rowData2['name'];
				$childNodeId=$rowData2['node_id'];
				
				if($kind==="node")
				{
					$resultString.= '<center><div name="'.$name.'-'.$port_name.'" class="product-info small-box bg-red-gradient nodeActuator" style="padding:5px; width:200px;" id="divActuator';
					$resultString.=$id.'-'.$port_name;
					$resultString.='"><center><h4>'.$probeName.'-'.$port_name;
					$resultString.='</h4></center></div> </center>';
				}
				else
				{
					
					// kind = aggregator
						
					// check whether it is a child of $nodeId
					//   - if so insert it in the result
					//   - otherwise do not insert it
					
					$query3="SELECT * from node_tree where parent_code='".db_escape($nodeId)."' && child_code='".db_escape($childNodeId)."'";
					$ris3=mysqli_query($conn,$query3) or die (mysqli_error($conn));
					$num=mysqli_num_rows($ris3);
					
					if($num!=0)
					{
						$resultString.= '<center><div name="'.$name.'-'.$port_name.'" class="product-info small-box bg-red-gradient nodeActuator" style="padding:5px; width:200px;" id="divActuator';
						$resultString.=$id.'-'.$port_name;
						$resultString.='"><center><h4>'.'('.$name.') '.$probeName.'-'.$port_name;
						$resultString.='</h4></center></div> </center>';
					}
					
					if($childNodeId==$nodeId)
					{
						
						$resultString.= '<center><div name="'.$name.'-'.$port_name.'" class="product-info small-box bg-red-gradient nodeActuator" style="padding:5px; width:200px;" id="divActuator';
						$resultString.=$id.'-'.$port_name;
						$resultString.='"><center><h4>'.'('.$name.') '.$probeName.'-'.$port_name;
						$resultString.='</h4></center></div> </center>';
						
					}
					
					
				}
				
			   
			  }
	 }
	 else
	 {
			   $text='There are no actuators in the network';             
			   $resultString='<li class="item"> <div class="product-img">';
			   $resultString.= '</div> <div class="product-info"> <a href="javascript::;" class="product-title">';
			   $resultString.= '</a> <span class="product-description">';
			   $resultString.= $text;
			   $resultString.='</span></div></li>';
				
	 }
	 return $resultString;
}



//inserts a rule in the database
function createString($id,$kind,$resultString,$userRuleString,$ruleName,$alarm,$alarmCleared,$hold,$holdActuation,$idDest)
{
		require_administrator();
	
	global $conn;
	$s = str_replace('%','&', $resultString);
	//$s = str_replace('%=','=', $s);
	

	if($ruleName!='Manual'){
	list($refNode, $refPorts) = rule_references($s);
	$query='INSERT INTO rules (nodeId,name,type,string,userString,alarm,alarmCleared,sec,out_sec,id_dest,ref_node,ref_ports) VALUES ("'.db_escape($id).'","'.db_escape($ruleName).'","'.db_escape($kind).'","'.db_escape($s).'","'.db_escape($userRuleString).'","'.db_escape($alarm).'","'.db_escape($alarmCleared).'","'.db_escape($hold).'","'.db_escape($holdActuation).'","'.db_escape($idDest).'","'.db_escape($refNode).'","'.db_escape($refPorts).'")';
	$ris=mysqli_query($conn,$query) or die ("query1: ".mysqli_error($conn));
	
	//get its id
	$query1='SELECT MAX(id) as id FROM rules';
	$ris1=mysqli_query($conn,$query1) or die ("query2: ".mysqli_error($conn));
	
	$rowData1=fetch_html($ris1);
	$newId=$rowData1['id'];
	}else
		$newId=0;

	
	// the id is the one of the rule: a newer action takes the place of one not yet sent
			$query='REPLACE INTO actions (id,nodeId,name,type,string,alarm,alarmCleared,sec,out_sec) VALUES ("'.db_escape($newId).'","'.db_escape($idDest).'","'.db_escape($ruleName).'","'.db_escape($kind).'","'.db_escape($s).'","'.db_escape($alarm).'","'.db_escape($alarmCleared).'","'.db_escape($hold).'","'.db_escape($holdActuation).'")';
	$ris=mysqli_query($conn,$query) or die ("query3: ".mysqli_error($conn));
	

	
	
}






















?>

