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
				
				countNodes();
				
		break;
		
		case 2:
				
				count_aggregators();
				
		break;
		
		case 3:
				
				count_sent_data();
				
		break;
		
		case 4:
				
				count_new_nodes();
			
		break;
		
		case 5:
				
				show_events();
				
		break;
		
		case 6:
				
				show_state();
				
		break;
	}

}


function countNodes()
{
	global $conn;
	$query1="SELECT COUNT(*) as temp FROM nodes";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed '.  mysqli_error($conn));
	while($rowData1=fetch_html($ris1))
	{
		$count=$rowData1['temp'];
	}	
	echo $count;
}

function emptyMap()
{
	global $conn;
	$query1="SELECT COUNT(*) as temp FROM nodes";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	$rowData1=fetch_html($ris1);
	$num=$rowData1['temp'];
	
	if($num>0)
	{
		echo "<h3 class='box-title' id='hmess2'></h3>";
	}
	else
	{
	    echo "<h3 class='box-title' id='hmess2'>NO NODES IN THE NETWORK</h3>";
	}
	   
}


function emptyChart($data)
{
	global $conn;
	$query1="SELECT COUNT(*) as temp FROM signals where DATE(inserted_at) = DATE('".db_escape($data)."')";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
    $rowData1=fetch_html($ris1);
	$num=$rowData1['temp'];
	
	if($num>0)
	{
		echo "<h3 class='box-title' id='hmess'></h3>";
	}
	else
	{
	    echo "<h3 class='box-title' id='hmess'>NO SIGNALS RECEIVED </h3>";
	}
	   
}


function count_aggregators()
{

	global $conn;
	$query1="SELECT COUNT(*) as temp FROM nodes where kind='aggregator'";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	while($rowData1=fetch_html($ris1))
	{
		$count=$rowData1['temp'];
	}	
	echo $count;
}
	


function count_sent_data()
{

	global $conn;
	$query1="SELECT COUNT(*) as temp FROM signals";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	while($rowData1=fetch_html($ris1))
	{
		$count=$rowData1['temp'];
	}	
	echo $count;

}

/*
function count_sent_data_today()
{

	$query1="SELECT COUNT(*) as temp FROM signals where inserted_at > DATE(now())";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	while($rowData1=fetch_html($ris1))
	{
		$count=$rowData1['temp'];
	}	
	echo $count;

}
*/
function count_new_nodes()
{
	
	global $conn;
	$query1="SELECT COUNT(*) as temp FROM probe";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	while($rowData1=fetch_html($ris1))
	{
		$count=$rowData1['temp'];
	}	
	echo $count;

}


function show_events()
{
	global $conn;
	$query1="SELECT event_type,content,inserted_at,event_id FROM events ORDER BY inserted_at DESC LIMIT 10";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	$num=mysqli_num_rows($ris1);
	if($num!=0)
	{
		while($rowData1=fetch_html($ris1))
		{
			$kind=$rowData1['event_type'];
			$id=$rowData1['event_id'];
			$data=$rowData1['inserted_at'];
			
			switch ($kind)
			{
								case "alarm":
								
									$img='<img src="img/alarm.svg" alt="alarm" style="width:30px; height:30px;" />';
								
								break;
								case "info":
								
									$img='<img src="img/info.svg" alt="information" style="width:30px; height:30px;"/>';
								
								break;
								case "maintenance":
								
									$img='<img src="img/maintenance.svg" alt="maintenance" style="width:30px; height:30px;"/>';
								
								break;
								
			}
			
			
			$text1=$rowData1['content'];		
			$text= shorten($text1, 50); // takes the first 50 characters
			
		
			
			$array=explode(' ', $data);			
			
			$resultString='<li class="item"> <a href="#" id="';
			$resultString.=$id;
			$resultString.='" onclick="changeDetails2(\''.$id.'\',\''.$data.'\')"><div class="product-img" style="padding:8px;">';
			$resultString.= $img;
			$resultString.= '</div> <div class="product-info"><p class="message"><small class="text-muted pull-right"><i class="fa fa-calendar"></i> '.$array[0].' <i class="fa fa-clock-o"></i> '.$array[1].'</small></p>';
			$resultString.= $kind;
			$resultString.= ' <span class="product-description"> ';
			$resultString.= $text;
			$resultString.='</span></div></a></li>';
											
			echo $resultString;
			
			
			//
			
			
		}
	}
	else
	{
			$text='There are no events to show';													
			$resultString='<li class="item"> <div class="product-img">';
			$resultString.= '</div> <div class="product-info"> <a href="javascript::;" class="product-title">';
			$resultString.= '</a> <span class="product-description">';
			$resultString.= $text;
			$resultString.='</span></div></li>';
											
			echo $resultString;
	}
}


function show_state()
{
	global $conn;
	$query1="SELECT kind,content,inserted_at FROM system_status ORDER BY inserted_at DESC";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	$num=mysqli_num_rows($ris1);
	if($num!=0)
	{
		while($rowData1=fetch_html($ris1))
		{
			$kind=$rowData1['kind'];
			$text=$rowData1['content'];													
			$resultString= '<li class="item"> <div class="product-img"> <img src="dist/img/default-50x50.gif" alt="Product Image"/> </div>';
			$resultString.= '<div class="product-info"> <a href="javascript::;" class="product-title">';
			$resultString.= $kind;
			$resultString.= '</a> <span class="product-description">';
			$resultString.= $text;
			$resultString.='</span></div></li>';
											
			echo $resultString;
		}
	}
	else
	{
			$kind='';
			$text='There are no states to show';													
			$resultString= '<li class="item">';
			$resultString.= '<div class="product-info"> <a href="javascript::;" class="product-title">';
			$resultString.= $kind;
			$resultString.= '</a> <span class="product-description">';
			$resultString.= $text;
			$resultString.='</span></div></li>';
											
			echo $resultString;
	}
}

?>