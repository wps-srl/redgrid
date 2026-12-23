<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

require_once __DIR__ . "/db_connection.php";

if(isset($_GET["fun"]))
{

	$function=$_GET["fun"];
	
	switch($function)
	{
		case 1:
				
				create_table($_GET["id"], $_GET["dat"], $_GET["tip"],$_GET["port"]);

		break;
		case 2:
                    
                create_chart($_GET["id"], $_GET["dat"],$_GET["port"], $_GET["tip"]);
                    	
		break;
        case 3:
                
				// builds the probe details table
                details($_GET["id"]);
                    	
		break;
		case 4:
                

				$probeId=$_GET["id"];
				nodeProbeKind($probeId);
                    	
		break;
		case 5:
                
				// builds the probe details table
				$nodeId=$_GET["nodeId"];
				$port_name=$_GET["port"];
				$rowData=$_GET["rowData"];
                details2($nodeId,$port_name,$rowData);
                    	
		break;
		case 6:
                
			   $id=$_GET["id"];
			  
			   streamingVideo($id,"opening","","","","");
                    	
		break;
		case 7:
				
			   $address=$_GET["address"];
			   $port_name=$_GET["port_name"];
			   $id=$_GET["id"];
			   $userName=$_GET["userName"];
			   $password=$_GET["password"];
			   statusStreaming($address,$port_name,$id,$userName,$password);
                    	
		break;
		case 8:
		
		       $address=$_GET["address"];
			   $port_name=$_GET["port_name"];
			   $userName=$_GET["userName"];
			   $password=$_GET["password"];
			   $id=$_GET["id"];
			   closeStreaming($id,$port_name,$address,$userName,$password);
			   
		
		break;
		case 9:
		
		   	   $kind=$_GET["kind"];
			   listFunctions($kind);
			   
		
		break;
		case 10:
		
		   	   $operator=$_GET["operator"];
			   $val=$_GET["val"];
			   $probeId=$_GET["id"];
			   directCommand($operator,$val,$probeId);
			   
		
		break;
		case 11:
				
				$probeId=$_GET["id"];
				//echo "output";
				probeKind($probeId);
		
		break;
		        
	}

}

function probeKind($id)
{
	
	global $conn;
	$query1='select kind,probe_id from probe where probe_id="'.db_escape($id).'"';
	$ris1=mysqli_query($conn,$query1) or die ("query1: ".mysqli_error($conn));
	$rowData1=fetch_html($ris1);
	
	$kind=$rowData1['kind'];
	
	$temp=substr($kind,0,6);
	
	if($temp=="output")
		echo $temp;
	else
		echo "no";
	
	
}

function directCommand($operator,$val,$id)
{
		require_administrator();

	global $conn;
	$string="";
	$commandKind="";
	$operatorKind="";
	//$address=1;
	//$operatorValue=$val;
	
	$query1='select node_code,probe_id,port_name from probe where probe_id="'.db_escape($id).'"';
	$ris1=mysqli_query($conn,$query1) or die ("query1: ".mysqli_error($conn));
	$rowData1=fetch_html($ris1);
	
	$nodeId=$rowData1['node_code'];
	$port_name=$rowData1['port_name'];
	
	$tempAddress=substr($port_name,2);
	$address=(int)$tempAddress;
	$address=$address-1;
	

	if($operator==="on" or $operator==="of")
	{
		$commandKind="directDigitalAction";
		$operatorKind="do";
		
		if($operator==="on")
			$operatorValue=1;
		else
			$operatorValue=0;
			
	}
	else
	{
		$commandKind="directAnalogAction";
		$operatorKind=$operator;
		$operatorValue=$val;
	}
	
	$string="write ".$operatorKind." ".$address." ".$operatorValue;
	
	
	
	$query='INSERT INTO actions (id,nodeId,name,type,string,alarm,alarmCleared,sec,out_sec) VALUES ("","'.db_escape($nodeId).'","","'.db_escape($commandKind).'","'.db_escape($string).'","","","","")';
	$ris=mysqli_query($conn,$query) or die ("query: ".mysqli_error($conn));
	
}


function listFunctions($kind)
{

	global $conn;
	$resultString="";
	$query1="select val,label from functions where kind='".db_escape($kind)."' or kind = 'conditionActuation'";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	
	while($rowData1=fetch_html($ris1))
	{
		$val=$rowData1['val'];
		$label=$rowData1['label'];
		$resultString.= "<option value='".$val."'>".$label."</option>";
		
	}
	
	echo $resultString;
	
}


function closeStreaming($id,$port_name,$address,$userName,$password)
{
		
		streamingVideo($id,"closing",$port_name,$address,$userName,$password);

}


function statusStreaming($address,$port_name,$id,$userName,$password)
{
	global $conn;
	$resultString=$port_name."_".$address."_".$id."_".$userName."_".$password;
	
	//echo $resultString;
	
	$query1="select type from actions where type='openStreaming' and string='".db_escape($resultString)."'";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	$num=mysqli_num_rows($ris1);
	if($num>0)
	{
		echo "no";		
	}
	else
	{
		echo "connected";
	}
	
}

  
function streamingVideo($idVideo,$action,$port,$ind,$userNameC,$passwordC)
{
	
	// get the id of the aggregator parent of idVideo
	global $conn;
	$query1="select parent_code,child_code from node_tree where child_code='".db_escape($idVideo)."'";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	@$rowData1=fetch_html($ris1);
	
	$aggregatorId=$rowData1['parent_code'];

	/*

	from the video_ports table select the first row whose node field is empty
	
		  - from this row take the port_name and server fields and concatenate them (server field: port_name field)
	
		  - store in the node field the id of the parent of idVideo (node that requested the transmission)
	
		  - insert a row in actions: kind=openStreaming, nodeId= node that requested the transmission, string: port_name field_server field
	
	*/
	
	$query1="select port_name,node,server,password,userName from video_ports where node='' order by port_name";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	
	$num=mysqli_num_rows($ris1);
	
	if($num>0)
	{
		
		@$rowData1=fetch_html($ris1);
		
		$port_name=$rowData1['port_name'];
		$server=$rowData1['server'];
		$userName=$rowData1['userName'];
		$password=$rowData1['password'];
		
		
		$address= $server.":".$port_name.":".$userName.":".$password;

		$string=$port_name."_".$server."_".$idVideo."_".$userName."_".$password;
		
		if($action==="opening")
		{		
	
			$query1="update video_ports set node='".db_escape($aggregatorId)."' where port_name='".db_escape($port_name)."'";
			$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
			@$rowData1=fetch_html($ris1);
	
			$query1="INSERT INTO actions VALUE('','','".db_escape($aggregatorId)."','openStreaming','".db_escape($string)."','','','','')";
			$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
		}
		
		echo html($address);
	}
	else
	{
		echo "failure";
	}
	
	
	if($action==="closing")
	{
		$string=$port."_".$ind."_".$idVideo."_".$userNameC."_".$passwordC;
		
		$query1="INSERT INTO actions VALUE('','','".db_escape($aggregatorId)."','closeStreaming','".db_escape($string)."','','','','')";
		$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	}		
	
	
	
	
	
}



function nodeProbeKind($probeId)
{
	global $conn;
	 $query1="select node_code,probe_id from probe where probe_id='".db_escape($probeId)."'";
	 $ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	 $rowData1=fetch_html($ris1);
	 
	 $nodeCode=$rowData1['node_code'];
	 
	 
	 $query1="select node_id,kind from nodes where node_id='".db_escape($nodeCode)."'";
	 $ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	 $rowData1=fetch_html($ris1);
	 
	 $nodeKind=$rowData1['kind'];
	 
	 echo $nodeKind;
	
	
}

function create_table($var1, $var2, $var3,$port_name)
{
    global $conn;
    if($var2==="none"){

    $query1="SELECT signal_id,node_code,measurement,DATE_FORMAT(inserted_at,'%d/%m/%Y %T') as dat FROM signals WHERE node_code='".db_escape($var1)."' && port='".db_escape($port_name)."'";
    
    }else if($var3 === "day")
    {
        $query1="SELECT signal_id,node_code,measurement,DATE_FORMAT(inserted_at,'%d/%m/%Y %T') as dat FROM signals WHERE node_code='".db_escape($var1)."' AND DATE_FORMAT(inserted_at,'%d/%m/%Y') ='".db_escape($var2)."' && port='".db_escape($port_name)."'";
    }else if($var3 === "month")
    {
        $query1="SELECT signal_id,node_code,measurement,DATE_FORMAT(inserted_at,'%d/%m/%Y %T') as dat FROM signals WHERE node_code='".db_escape($var1)."' AND DATE_FORMAT(inserted_at,'%m/%Y') ='".db_escape($var2)."' && port='".db_escape($port_name)."'";
    }else if($var3 === "year")
    {
        $query1="SELECT signal_id,node_code,measurement,DATE_FORMAT(inserted_at,'%d/%m/%Y %T') as dat FROM signals WHERE node_code='".db_escape($var1)."' AND YEAR(inserted_at) ='".db_escape($var2)."' && port='".db_escape($port_name)."'";
    }
    
    $ris1=mysqli_query($conn,$query1) or die ('query1 failed');
        //then add an if on the number of rows, if 0 write nothing
        //rebuild the whole table here
        $count = '<table id="tableNodes" class="table table-bordered table-hover">';
        $count .= '<thead><tr><th>ID</th><th>Node ID</th><th>Data sent</th>';
        $count .= '<th>Transmission date</th></tr></thead>';
    
        $count .= "<tbody id='nodes'>";
	while($rowData1=fetch_html($ris1))
	{
                $count .= "<tr>";
				$count .= "<td>".$rowData1['signal_id']."</td>";
                $count .= "<td>".$rowData1['node_code']."</td>";
                $count .= "<td>".$rowData1['measurement']."</td>";
                $count .= "<td>".$rowData1['dat']."</td>";
                $count .= "</tr>";
	}	
        $count.= "</tbody></table>";
	echo $count;  
}

function details($var)
{

	global $conn;
    $query1="SELECT probe_id,node_code,port_name,kind,name,parameters FROM probe WHERE probe_id=".db_number($var)."";
	$ris1=mysqli_query($conn,$query1) or die ('query1 details failed '.  mysqli_error($conn));
							
	$rowData1=fetch_html($ris1);
		
    $res =  $rowData1['node_code'].",".$rowData1['port_name'].",".$rowData1['kind'].",".$rowData1['name'].",".$rowData1['parameters'];
    

    echo $res;
	//echo $rowData1['node_code'];
}

function details2($nodeId,$port_name,$rowData)
{

	global $conn;
    $query1="SELECT probe_id,node_code,port_name,kind,name,parameters FROM probe WHERE node_code='".db_escape($nodeId)."' and port_name='".db_escape($port_name)."'";
	$ris1=mysqli_query($conn,$query1) or die ('query1 details failed '.  mysqli_error($conn));
							
	$rowData1=fetch_html($ris1);
		
    $res =  $rowData1['node_code'].",".$rowData1['port_name'].",".$rowData1['kind'].",".$rowData1['name'].",".$rowData1['parameters'].",".html($rowData);
    

    echo $res;
	//echo $rowData1['node_code'];
}

function signals_table($var){
    
	
	global $conn;
    $query1="SELECT signal_id,node_code,measurement,DATE_FORMAT(inserted_at,'%d/%m/%Y %T') as dat FROM signals WHERE node_code='".db_escape($var)."'";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
        //then add an if on the number of rows, if 0 write nothing
        $count = "";
	while($rowData1=fetch_html($ris1))
	{
                $count .= "<tr>";
		$count .= "<td>".$rowData1['signal_id']."</td>";
                $count .= "<td>".$rowData1['node_code']."</td>";
                $count .= "<td>".$rowData1['measurement']."</td>";
                $count .= "<td>".$rowData1['dat']."</td>";
                $count .= "</tr>";
	}	
	echo $count;
    
}

function count_sent_data_single($var)
{
	global $conn;
	$query1="SELECT COUNT(*) as temp FROM signals WHERE node_code='".db_escape($var)."'";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	while($rowData1=fetch_html($ris1))
	{
		$count=$rowData1['temp'];
	}	
	echo $count;

}

function map_center($var)
{

	global $conn;
    $query1="SELECT latitude,longitude FROM nodes WHERE node_id='".db_escape($var)."'";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
							
	$rowData1=fetch_html($ris1);
	$latitude=$rowData1['latitude'];
	$longitude=$rowData1['longitude'];
													
													
	$pos= 'var latlng = new google.maps.LatLng(';
	$pos.= $latitude;
	$pos.=',';
	$pos.= $longitude;
	$pos.=');';
													
	return $pos;
}

function create_marker($var)
{

	
	global $conn;
    $query1="SELECT latitude,longitude,name FROM nodes WHERE node_id='".db_escape($var)."'";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	while($rowData1=fetch_html($ris1))
	{
	    if($rowData1['latitude']==null || $rowData1['longitude']==null)
			continue;
		
		$latitude=$rowData1['latitude'];
		$longitude=$rowData1['longitude'];
		$name=$rowData1['name'];
												
		$marker = 'var myLatlng = new google.maps.LatLng(';
		$marker .= $latitude;
		$marker .= ',';
		$marker .= $longitude;
		$marker .= ');';
		$marker .= 'var marker = new google.maps.Marker({ position: myLatlng, map: mymap,title:';
		$marker .= '"';
		$marker .= $name;
		$marker .= '"';
		$marker .= '});';

		return $marker;
	}	

}

function ajax_map($id)
{

	
	$pos= map_center($id);
	
        $marker = create_marker($id);
	$marker .= '+';

	
		$ris=$pos.'-'.$marker;
		echo $ris;
}

function chart($var)
	  {
		global $conn;
		$day= date("d");
		$month= date("m");
		$year= date("Y");


		$query1="SELECT date_format(inserted_at,'%Y:%m:%d %H:%i:%S') inserted_at FROM signals WHERE node_code='".db_escape($var)."'";

		$ris1=mysqli_query($conn,$query1) or die ('query1 failed');									
		
		$cont00=0; $cont01=0; $cont02=0; $cont03=0;$cont04=0;$cont05=0;$cont06=0;$cont07=0;$cont08=0;$cont09=0;$cont10=0;$cont11=0;$cont12=0;$cont13=0;$cont14=0;$cont15=0;$cont16=0;$cont17=0;$cont18=0;$cont19=0;$cont20=0;$cont21=0;$cont22=0;$cont23=0;			
		$all=0;
		$tempD='';
		while($rowData1=fetch_html($ris1))
		//$rowData1=fetch_html($ris1);
		{
	
			$num=mysqli_num_rows($ris1);
			$data=$rowData1['inserted_at'];
			//echo $data,'<br><br>';
			$array=explode(":", $data);
			$array2=explode(" ", $array[2]);
			
			
			
			//f (mktime(0,0,0,$month,$day,$year)<mktime(0,0,0)) {
			
			
			
			//select the results with the current date
			if($array[0]== $year && $array[1]== $month && $array2[0]== $day )
			{
			
			  //echo $array2[1];
			  $all++;
				
				switch ($array2[1]) 
				{
								case '00':
									$cont00++;
								break;
								
								case '01':
									$cont01++;
								break;
								
								case '02':
									$cont02++;
								break;
							
								case '03':
									$cont03++;
								break;
								
								case '04':
									$cont04++;
								break;
								
								case '05':
									$cont05++;
								break;
								
								case '06':
									$cont06++;
								break;
								
								case '07':
									$cont07++;
								break;
								
								case '08':
									$cont08++;
								break;
								
								case '09':
									$cont09++;
								break;
								
								case '10':
									$cont10++;
								break;
								
								case '11':
									$cont11++;
								break;
								
								case '12':
									$cont12++;
								break;
		
								case '13':
									$cont13++;
								break;
								
								case '14':
									$cont14++;
								break;
								
								case '15':
									$cont15++;
								break;
								
								case '16':
									$cont16++;
								break;
								
								case '17':
									$cont17++;
								break;
								
								case '18':
									$cont18++;
								break;
								
								case '19':
									$cont19++;
								break;
								
								case '20':
									$cont20++;
								break;
								
								case '21':
									$cont21++;
								break;							
				
								case '22':
									$cont22++;
								break;
								
								case '23':
									$cont23++;
								break;
																
				}
				
				//string with the data to show in the chart
				
				/*$tempD='data:[';
				$tempD.=$cont00;
				$tempD.=',';
				$tempD.=$cont01;
				$tempD.=',';
				$tempD.=$cont02;
				$tempD.=',';
				$tempD.=$cont03;
				$tempD.=',';
				$tempD.=$cont04;
				$tempD.=',';
				$tempD.=$cont05;
				$tempD.=',';
				$tempD.=$cont06;
				$tempD.=',';
				$tempD.=$cont07;
				$tempD.=',';
				$tempD.=$cont08;
				$tempD.=',';
				$tempD.=$cont09;
				$tempD.=',';
				$tempD.=$cont10;
				$tempD.=',';
				$tempD.=$cont11;
				$tempD.=',';
				$tempD.=$cont12;
				$tempD.=',';
				$tempD.=$cont13;
				$tempD.=',';
				$tempD.=$cont14;
				$tempD.=',';
				$tempD.=$cont15;
				$tempD.=',';
				$tempD.=$cont16;
				$tempD.=',';
				$tempD.=$cont17;
				$tempD.=',';
				$tempD.=$cont18;
				$tempD.=',';
				$tempD.=$cont19;
				$tempD.=',';
				$tempD.=$cont20;
				$tempD.=',';
				$tempD.=$cont21;
				$tempD.=',';
				$tempD.=$cont22;
				$tempD.=',';
				$tempD.=$cont23;
				$tempD.=']';
				
				*/							
				
			}
			
			//echo $tempD;
	
	}
        
        $tempD='data:[';
				$tempD.=$cont00;
				$tempD.=',';
				$tempD.=$cont01;
				$tempD.=',';
				$tempD.=$cont02;
				$tempD.=',';
				$tempD.=$cont03;
				$tempD.=',';
				$tempD.=$cont04;
				$tempD.=',';
				$tempD.=$cont05;
				$tempD.=',';
				$tempD.=$cont06;
				$tempD.=',';
				$tempD.=$cont07;
				$tempD.=',';
				$tempD.=$cont08;
				$tempD.=',';
				$tempD.=$cont09;
				$tempD.=',';
				$tempD.=$cont10;
				$tempD.=',';
				$tempD.=$cont11;
				$tempD.=',';
				$tempD.=$cont12;
				$tempD.=',';
				$tempD.=$cont13;
				$tempD.=',';
				$tempD.=$cont14;
				$tempD.=',';
				$tempD.=$cont15;
				$tempD.=',';
				$tempD.=$cont16;
				$tempD.=',';
				$tempD.=$cont17;
				$tempD.=',';
				$tempD.=$cont18;
				$tempD.=',';
				$tempD.=$cont19;
				$tempD.=',';
				$tempD.=$cont20;
				$tempD.=',';
				$tempD.=$cont21;
				$tempD.=',';
				$tempD.=$cont22;
				$tempD.=',';
				$tempD.=$cont23;
				$tempD.=']';
        echo $tempD;
          }

							//id   //data  //searchKind
    function create_chart($var1, $var2,$port_name, $var3)
	  {
	  
	  
		global $conn;
	   // echo $var1.'<br><br>';
		$day= date("d");
		$month= date("m");
		$year= date("Y");

                if($var2 ==="none")
				{
                    $query1="SELECT date_format(inserted_at,'%Y:%m:%d %H:%i:%S') inserted_at FROM signals WHERE node_code='".db_escape($var1)."' && port='".db_escape($port_name)."'"; 
                }
				else if($var3 === "day")
				{
                    $query1="SELECT date_format(inserted_at,'%Y:%m:%d %H:%i:%S') inserted_at FROM signals WHERE node_code='".db_escape($var1)."' AND DATE_FORMAT(inserted_at,'%d/%m/%Y') ='".db_escape($var2)."' AND port='".db_escape($port_name)."'";
                }
				else if($var3 === "month")
				{
                   $query1="SELECT date_format(inserted_at,'%Y:%m:%d %H:%i:%S') inserted_at FROM signals WHERE node_code='".db_escape($var1)."' AND DATE_FORMAT(inserted_at,'%m/%Y') ='".db_escape($var2)."' AND port='".db_escape($port_name)."'";
                }
				else if($var3 === "year")
				{
                   $query1="SELECT date_format(inserted_at,'%Y:%m:%d %H:%i:%S') inserted_at FROM signals WHERE node_code='".db_escape($var1)."' AND YEAR(inserted_at) ='".db_escape($var2)."' AND port='".db_escape($port_name)."'";
                }
                
		$ris1=mysqli_query($conn,$query1) or die ('query1 failed');									
		
		$cont00=0; $cont01=0; $cont02=0; $cont03=0;$cont04=0;$cont05=0;$cont06=0;$cont07=0;$cont08=0;$cont09=0;$cont10=0;$cont11=0;$cont12=0;$cont13=0;$cont14=0;$cont15=0;$cont16=0;$cont17=0;$cont18=0;$cont19=0;$cont20=0;$cont21=0;$cont22=0;$cont23=0;			
		$cont24=0;$cont25=0;$cont26=0;$cont27=0;$cont28=0;$cont29=0;$cont30=0;$cont31=0;
                $all=0;
		$tempD='';
		while($rowData1=fetch_html($ris1))
		//$rowData1=fetch_html($ris1);
		{
	
			$num=mysqli_num_rows($ris1);
			$data=$rowData1['inserted_at'];
			//echo $data,'<br><br>';
			$array=explode(":", $data); //will hold y:m:d h:i:s
			$array2=explode(" ", $array[2]); //splits the space between d and h, so d=ar2[0] and h=ar2[1]
                        
                        if($var2 !== "none"){
                            $all++;
				if($var3 === "year"){
				switch ($array[1]) //then count the months
				{

								case '01':
									$cont01++;
								break;
								
								case '02':
									$cont02++;
								break;
							
								case '03':
									$cont03++;
								break;
								
								case '04':
									$cont04++;
								break;
								
								case '05':
									$cont05++;
								break;
								
								case '06':
									$cont06++;
								break;
								
								case '07':
									$cont07++;
								break;
								
								case '08':
									$cont08++;
								break;
								
								case '09':
									$cont09++;
								break;
								
								case '10':
									$cont10++;
								break;
								
								case '11':
									$cont11++;
								break;
								
								case '12':
									$cont12++;
								break;
																
				}
                                }else if($var3 === "month"){
				switch ($array2[0]) //then count the days
				{

								case '01':
									$cont01++;
								break;
								
								case '02':
									$cont02++;
								break;
							
								case '03':
									$cont03++;
								break;
								
								case '04':
									$cont04++;
								break;
								
								case '05':
									$cont05++;
								break;
								
								case '06':
									$cont06++;
								break;
								
								case '07':
									$cont07++;
								break;
								
								case '08':
									$cont08++;
								break;
								
								case '09':
									$cont09++;
								break;
								
								case '10':
									$cont10++;
								break;
								
								case '11':
									$cont11++;
								break;
								
								case '12':
									$cont12++;
								break;
                                                                case '13':
									$cont13++;
								break;
								
								case '14':
									$cont14++;
								break;
								
								case '15':
									$cont15++;
								break;
								
								case '16':
									$cont16++;
								break;
								
								case '17':
									$cont17++;
								break;
								
								case '18':
									$cont18++;
								break;
								
								case '19':
									$cont19++;
								break;
								
								case '20':
									$cont20++;
								break;
								
								case '21':
									$cont21++;
								break;							
				
								case '22':
									$cont22++;
								break;
								
								case '23':
									$cont23++;
								break;
                                                                case '24':
									$cont24++;
								break;
								
								case '25':
									$cont25++;
								break;
								
								case '26':
									$cont26++;
								break;
								
								case '27':
									$cont27++;
								break;
								
								case '28':
									$cont28++;
								break;
								
								case '29':
									$cont29++;
								break;
								
								case '30':
									$cont30++;
								break;
								
								case '31':
									$cont31++;
								break;

																
				}				
                                }else if($var3==="day"){
                                    switch ($array2[1]) 
				{
								case '00':
									$cont00++;
								break;
								
								case '01':
									$cont01++;
								break;
								
								case '02':
									$cont02++;
								break;
							
								case '03':
									$cont03++;
								break;
								
								case '04':
									$cont04++;
								break;
								
								case '05':
									$cont05++;
								break;
								
								case '06':
									$cont06++;
								break;
								
								case '07':
									$cont07++;
								break;
								
								case '08':
									$cont08++;
								break;
								
								case '09':
									$cont09++;
								break;
								
								case '10':
									$cont10++;
								break;
								
								case '11':
									$cont11++;
								break;
								
								case '12':
									$cont12++;
								break;
		
								case '13':
									$cont13++;
								break;
								
								case '14':
									$cont14++;
								break;
								
								case '15':
									$cont15++;
								break;
								
								case '16':
									$cont16++;
								break;
								
								case '17':
									$cont17++;
								break;
								
								case '18':
									$cont18++;
								break;
								
								case '19':
									$cont19++;
								break;
								
								case '20':
									$cont20++;
								break;
								
								case '21':
									$cont21++;
								break;							
				
								case '22':
									$cont22++;
								break;
								
								case '23':
									$cont23++;
								break;
																
				}
                                }
			
                        }else{
                        
			//select the results with the current date
			if($array[0]== $year && $array[1]== $month && $array2[0]== $day )
			{
			
			  //echo $array2[1];
			  $all++;
				
				switch ($array2[1]) 
				{
								case '00':
									$cont00++;
								break;
								
								case '01':
									$cont01++;
								break;
								
								case '02':
									$cont02++;
								break;
							
								case '03':
									$cont03++;
								break;
								
								case '04':
									$cont04++;
								break;
								
								case '05':
									$cont05++;
								break;
								
								case '06':
									$cont06++;
								break;
								
								case '07':
									$cont07++;
								break;
								
								case '08':
									$cont08++;
								break;
								
								case '09':
									$cont09++;
								break;
								
								case '10':
									$cont10++;
								break;
								
								case '11':
									$cont11++;
								break;
								
								case '12':
									$cont12++;
								break;
		
								case '13':
									$cont13++;
								break;
								
								case '14':
									$cont14++;
								break;
								
								case '15':
									$cont15++;
								break;
								
								case '16':
									$cont16++;
								break;
								
								case '17':
									$cont17++;
								break;
								
								case '18':
									$cont18++;
								break;
								
								case '19':
									$cont19++;
								break;
								
								case '20':
									$cont20++;
								break;
								
								case '21':
									$cont21++;
								break;							
				
								case '22':
									$cont22++;
								break;
								
								case '23':
									$cont23++;
								break;
																
				}
									
				
			}
                        }
	
	}
        
        if($var3 === "year"){
            $tempD='data:[';$tempD.=$cont01;$tempD.=',';$tempD.=$cont02;$tempD.=',';
	$tempD.=$cont03;$tempD.=',';$tempD.=$cont04;$tempD.=',';$tempD.=$cont05;$tempD.=',';$tempD.=$cont06;
	$tempD.=',';$tempD.=$cont07;$tempD.=',';$tempD.=$cont08;$tempD.=',';$tempD.=$cont09;$tempD.=',';
	$tempD.=$cont10;$tempD.=',';$tempD.=$cont11;$tempD.=',';$tempD.=$cont12;$tempD.=']';
        echo $tempD;
        }else if($var3 === "month"){
            $tempD='data:[';$tempD.=$cont01;$tempD.=',';$tempD.=$cont02;$tempD.=',';
	$tempD.=$cont03;$tempD.=',';$tempD.=$cont04;$tempD.=',';$tempD.=$cont05;$tempD.=',';$tempD.=$cont06;
	$tempD.=',';$tempD.=$cont07;$tempD.=',';$tempD.=$cont08;$tempD.=',';$tempD.=$cont09;$tempD.=',';
	$tempD.=$cont10;$tempD.=',';$tempD.=$cont11;$tempD.=',';$tempD.=$cont12;$tempD.=',';$tempD.=$cont13;
	$tempD.=',';$tempD.=$cont14;$tempD.=',';$tempD.=$cont15;$tempD.=',';$tempD.=$cont16;$tempD.=',';
	$tempD.=$cont17;$tempD.=',';$tempD.=$cont18;$tempD.=',';$tempD.=$cont19;$tempD.=',';$tempD.=$cont20;
	$tempD.=',';$tempD.=$cont21;$tempD.=',';$tempD.=$cont22;$tempD.=',';$tempD.=$cont23;$tempD.=',';$tempD.=$cont24;$tempD.=',';
	$tempD.=$cont25;$tempD.=',';$tempD.=$cont26;$tempD.=',';$tempD.=$cont27;$tempD.=',';$tempD.=$cont28;
	$tempD.=',';$tempD.=$cont29;$tempD.=',';$tempD.=$cont30;$tempD.=',';$tempD.=$cont31;$tempD.=']';
        echo $tempD;
        }else if($var2 === "none" || $var3 === "day"){
        $tempD='data:[';$tempD.=$cont00;$tempD.=',';$tempD.=$cont01;$tempD.=',';$tempD.=$cont02;$tempD.=',';
	$tempD.=$cont03;$tempD.=',';$tempD.=$cont04;$tempD.=',';$tempD.=$cont05;$tempD.=',';$tempD.=$cont06;
	$tempD.=',';$tempD.=$cont07;$tempD.=',';$tempD.=$cont08;$tempD.=',';$tempD.=$cont09;$tempD.=',';
	$tempD.=$cont10;$tempD.=',';$tempD.=$cont11;$tempD.=',';$tempD.=$cont12;$tempD.=',';$tempD.=$cont13;
	$tempD.=',';$tempD.=$cont14;$tempD.=',';$tempD.=$cont15;$tempD.=',';$tempD.=$cont16;$tempD.=',';
	$tempD.=$cont17;$tempD.=',';$tempD.=$cont18;$tempD.=',';$tempD.=$cont19;$tempD.=',';$tempD.=$cont20;
	$tempD.=',';$tempD.=$cont21;$tempD.=',';$tempD.=$cont22;$tempD.=',';$tempD.=$cont23;$tempD.=']';
        echo $tempD;}
          }
          
?>