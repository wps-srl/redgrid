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
				
				$data=$_GET["dat"];
				$temp=explode("/",$data);
				$timeStamp = mktime(0,0,0,date_part($temp,1),date_part($temp,0),date_part($temp,2));
							
				showDayEvents($timeStamp);
				
		break;
		
		case 2:
		
				$data=$_GET["dat"];
				$temp=explode("/",$data);
				$timeStamp = mktime(0,0,0,date_part($temp,0),1,date_part($temp,1));
				showMonthEvents($timeStamp);
				
		break;
		
		case 3:
				
				$data=$_GET["dat"];
				$timeStamp = mktime(0,0,0,1,1,date_part($data));
				showYearEvents($timeStamp);
				
		break;
		
		case 4:
				
				$data=$_GET["dat"];
				
				$temp=explode("/",$data);
				$timeStamp = mktime(0,0,0,date_part($temp,1),date_part($temp,0),date_part($temp,2));
								
				$data2=$_GET["dat2"];
				$temp2=explode("/",$data2);
				$timeStamp2 = mktime(0,0,0,date_part($temp2,1),date_part($temp2,0),date_part($temp2,2));
			    showIntervalEvents($timeStamp,$timeStamp2);
			
		break;
		
		case 5:
				
				showAllEvents();
				
		break;
		
		case 6:
				
				$id=$_GET["id"];
				updateDetails($id);
				
		break;
		
	}

}





function showDayEvents($timeS)
{

	global $conn;
	$day= date("d",$timeS);
	$month= date("m",$timeS);
	$year= date("Y",$timeS);
	
	//echo $day,'<br>',$month,'<br>',$year,'<br><br>';
	
	$data="".$year.":".$month.":".$day."";
	//echo $data,'<br>';

	$query1="SELECT event_type,content,inserted_at,event_id FROM events where Date(inserted_at) = DATE('".db_escape($data)."') ORDER BY inserted_at DESC";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	$num=mysqli_num_rows($ris1);
	
	$resultString='<ul id="ulEvents2" class="products-list product-list-in-box">';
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
								
									$img='<img src="img/alarm.svg" alt="alarm" style="width:30px; height:30px;"  />';
								
								break;
								case "info":
								
									$img='<img src="img/info.svg" alt="information" style="width:30px; height:30px;"  />';
								
								break;
								case "maintenance":
								
									$img='<img src="img/maintenance.svg" alt="maintenance" style="width:30px; height:30px;"  />';
								
								break;
								
			}
			
			
			//if (strlen($text > 121) { $text_to_truncate .=" [...]";}
			
			$text=$rowData1['content'];	

			
			$array=explode(' ', $data);	
			
			$resultString.='<li class="item"> <a href="#" id="';
			$resultString.=$id;
			$resultString.='" onclick="changeDetails(\''.$id.'\')"><div class="product-img" style="padding:8px;">';
			$resultString.= $img;
			$resultString.= '</div> <div class="product-info"><p class="message"></p>';
			$resultString.= $kind;
			$resultString.= '<span class="product-description">';
			$resultString.= $text;
			$resultString.='</span></div></a></li>';
			
			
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
	
	}
	
	echo $resultString;
}



function showMonthEvents($timeS)
{

	global $conn;
	$month= date("m",$timeS);
	$year= date("Y",$timeS);
	//echo $month,'<br>',$year,'<br><br>';
	
	$query1="SELECT event_type,content,inserted_at,event_id FROM events ORDER BY inserted_at DESC";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	$num=mysqli_num_rows($ris1);
	
	$resultString='<ul id="ulEvents2" class="products-list product-list-in-box">';
	if($num!=0)
	{
		while($rowData1=fetch_html($ris1))
		{
			$kind=$rowData1['event_type'];
			$id=$rowData1['event_id'];
			
			$data=$rowData1['inserted_at'];
			//echo $data,'<br><br>';
			$array=explode(" ", $data);
			$array2=explode("-", $array[0]);
			
			//echo $array2[0],'<br>',$array2[1],'<br>',$array2[2],'<br><br>';
			//echo $array2[0],'<br><br>';
			
			//select the results with the date given as parameter
			if($array2[0]== $year && $array2[1]== $month)
			{			
			
						switch ($kind)
						{
											case "alarm":
											
												$img='<img src="img/alarm.svg" alt="Product Image" style="width:30px; height:30px;"  />';
											
											break;
											case "info":
											
												$img='<img src="img/info.svg" alt="Product Image" style="width:30px; height:30px;"  />';
											
											break;
											case "maintenance":
											
												$img='<img src="img/maintenance.svg" alt="Product Image" style="width:30px; height:30px;"  />';
											
											break;
											
						}
						$data=$rowData1['inserted_at'];
						$text=$rowData1['content'];													
						$array=explode(' ', $data);	
						
						$resultString.='<li class="item"> <a href="#" id="';
						$resultString.=$id;
						$resultString.='" onclick="changeDetails(\''.$id.'\')"><div class="product-img" style="padding:8px;">';
						$resultString.= $img;
						$resultString.= '</div> <div class="product-info"><p class="message"></p>';
						$resultString.= $kind;
						$resultString.= '<span class="product-description">';
						$resultString.= $text;
						$resultString.='</span></div></a></li>';
			}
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
	
	}
	
	echo $resultString;
}

	


function showYearEvents($timeS)
{

	global $conn;

	$year= date("Y",$timeS);
	//echo $month,'<br>',$year,'<br><br>';
	
	$query1="SELECT event_type,content,inserted_at,event_id FROM events ORDER BY inserted_at DESC";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	$num=mysqli_num_rows($ris1);
	
	$resultString='<ul id="ulEvents2" class="products-list product-list-in-box">';
	if($num!=0)
	{
		while($rowData1=fetch_html($ris1))
		{
			$kind=$rowData1['event_type'];
			$id=$rowData1['event_id'];
			
			$data=$rowData1['inserted_at'];
			//echo $data,'<br><br>';
			$array=explode(" ", $data);
			$array2=explode("-", $array[0]);
			
			//echo $array2[0],'<br>',$array2[1],'<br>',$array2[2],'<br><br>';
			//echo $array2[0],'<br><br>';
			
			//select the results with the date given as parameter
			if($array2[0]== $year)
			{			
			
						switch ($kind)
						{
											case "alarm":
											
												$img='<img src="img/alarm.svg" alt="Product Image" style="width:30px; height:30px;"  />';
											
											break;
											case "info":
											
												$img='<img src="img/info.svg" alt="Product Image" style="width:30px; height:30px;"  />';
											
											break;
											case "maintenance":
											
												$img='<img src="img/maintenance.svg" alt="Product Image" style="width:30px; height:30px;"  />';
											
											break;
											
						}
						$data=$rowData1['inserted_at'];	
						$text=$rowData1['content'];													
						$array=explode(' ', $data);	
						
						$resultString.='<li class="item"> <a href="#" id="';
						$resultString.=$id;
						$resultString.='" onclick="changeDetails(\''.$id.'\')"><div class="product-img" style="padding:8px;">';
						$resultString.= $img;
						$resultString.= '</div> <div class="product-info"><p class="message"></p>';
						$resultString.= $kind;
						$resultString.= '<span class="product-description">';
						$resultString.= $text;
						$resultString.='</span></div></a></li>';
			}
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
	
	}
	
	echo $resultString;

}

function showIntervalEvents($timeS,$timeS2)
{

	global $conn;
	$day= date("d",$timeS);
	$month= date("m",$timeS);
	$year= date("Y",$timeS);
	
	$day2= date("d",$timeS2);
	$month2= date("m",$timeS2);
	$year2= date("Y",$timeS2);
	
	//echo $day,'<br>',$month,'<br>',$year,'<br><br>';
	
	$data1="".$year.":".$month.":".$day."";
	$data2="".$year2.":".$month2.":".$day2."";
	//echo $data,'<br>';

	$query1="SELECT event_type,content,inserted_at,event_id FROM events where DATE(inserted_at) <= DATE('".db_escape($data2)."')&& DATE(inserted_at)>DATE('".db_escape($data1)."') ORDER BY inserted_at DESC";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	$num=mysqli_num_rows($ris1);
	
	$resultString='<ul id="ulEvents2" class="products-list product-list-in-box">';
	if($num!=0)
	{
		while($rowData1=fetch_html($ris1))
		{
			$kind=$rowData1['event_type'];
			$id=$rowData1['event_id'];
			
			switch ($kind)
			{
								case "alarm":
								
									$img='<img src="img/alarm.svg" alt="Product Image" style="width:30px; height:30px;"  />';
								
								break;
								case "info":
								
									$img='<img src="img/info.svg" alt="Product Image" style="width:30px; height:30px;"  />';
								
								break;
								case "maintenance":
								
									$img='<img src="img/maintenance.svg" alt="Product Image" style="width:30px; height:30px;"  />';
								
								break;
								
			}
			
			$text=$rowData1['content'];	
			$data=$rowData1['inserted_at'];
			$array=explode(' ', $data);	
			
			$resultString.='<li class="item"> <a href="#" id="';
			$resultString.=$id;
			$resultString.='" onclick="changeDetails(\''.$id.'\')"><div class="product-img" style="padding:8px;">';
			$resultString.= $img;
			$resultString.= '</div> <div class="product-info"><p class="message"></i> '.$array[1].'</small></p>';
			$resultString.= $kind;
			$resultString.= '<span class="product-description">';
			$resultString.= $text;
			$resultString.='</span></div></a></li>';
			
			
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
	
	}
	
	echo $resultString;


}



function showAllEvents()
{
	global $conn;
	$query1="SELECT event_type,content,inserted_at,event_id FROM events ORDER BY inserted_at DESC";
	$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
	$num=mysqli_num_rows($ris1);
	
	$resultString='<ul id="ulEvents2" class="products-list product-list-in-box">';
	if($num!=0)
	{
		while($rowData1=fetch_html($ris1))
		{
			$kind=$rowData1['event_type'];
			$id=$rowData1['event_id'];
			
			switch ($kind)
			{
								case "alarm":
								
									$img='<img src="img/alarm.svg" alt="Product Image" style="width:30px; height:30px;" />';
								
								break;
								case "info":
								
									$img='<img src="img/info.svg" alt="Product Image" style="width:30px; height:30px;"  />';
								
								break;
								case "maintenance":
								
									$img='<img src="img/maintenance.svg" alt="Product Image" style="width:30px; height:30px;"  />';
								
								break;
								
			}
			
			$text=$rowData1['content'];													
			
			
			$resultString.='<li class="item"> <a href="#" id="';
			$resultString.=$id;
			$resultString.='" onclick="changeDetails(\''.$id.'\')"><div class="product-img" style="padding:8px;">';
			$resultString.= $img;
			$resultString.= '</div> <div class="product-info">';
			$resultString.= $kind;
			$resultString.= '<span class="product-description">';
			$resultString.= $text;
			$resultString.='</span></div></a></li>';
			
			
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
	
	}
	
	echo $resultString;
}




function updateDetails($id)
{
		global $conn;
		$query1="SELECT event_type,content,inserted_at, event_id FROM events WHERE event_id= '".db_escape($id)."'";
		$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
		$num=mysqli_num_rows($ris1);
		if($num!=0)
		{
				$rowData1=fetch_html($ris1);
				$kind=$rowData1['event_type'];
				$content=$rowData1['content'];
				$data=$rowData1['inserted_at'];
				
				$resultString='<form role="form"> <div class="form-group"><label>Event type</label> <input type="text" class="form-control" value="';
				$resultString.=$kind;
				$resultString.='" disabled /></div>';
				$resultString.='<div class="form-group"><label>Description</label><textarea class="form-control" rows="4" disabled>';
				$resultString.=$content;
				$resultString.='</textarea></div>';
				$resultString.='<div class="form-group"> <label>Date</label><input type="text" class="form-control" value="';
				$resultString.=$data;
				$resultString.='" disabled/></div>';
				$resultString.='</div></form>';
	
		}
		else
		{
				$resultString='<form role="form"> <div class="form-group"><label>Event type</label> <input type="text" class="form-control" value="no data"';
				$resultString.=' disabled /></div>';
				$resultString.='<div class="form-group"><label>Description</label><textarea class="form-control" rows="4" disabled>';
				$resultString.='no data to show';
				$resultString.='</textarea></div>';
				$resultString.='<div class="form-group"><label>Date</label><input type="text" class="form-control" value="no data"';
				$resultString.=' disabled/></div>';
				$resultString.='</div></form>';
		}
		echo $resultString;

}
