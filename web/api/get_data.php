<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";

			/////////////////////////////////////////////////////////////////////////////
			//returns the data sent by a node in the given time range
			/////////////////////////////////////////////////////////////////////////////
			
			// id of the requested node
			$id=$_GET["id"];

			// test id
			//$id='aaa';
			
			// first date of the range
			$data=$_GET["dat"];
			
			//test date
			//$data='01/05/2015';
			$temp=explode("/",$data);
			$timeS = mktime(0,0,0,date_part($temp,1),date_part($temp,0),date_part($temp,2));
								
			// second date of the range
			$data2=$_GET["dat2"];
			
			// test date
			//$data2='30/07/2015';
			$temp2=explode("/",$data2);
			$timeS2 = mktime(0,0,0,date_part($temp2,1),date_part($temp2,0),date_part($temp2,2));

			
			$day= date("d",$timeS);
			$month= date("m",$timeS);
			$year= date("Y",$timeS);

	
			$day2= date("d",$timeS2);
			$month2= date("m",$timeS2);
			$year2= date("Y",$timeS2);

			
			$data1="".$year.":".$month.":".$day."";
			$data2="".$year2.":".$month2.":".$day2."";

			$resultString="";
			
			$query1="SELECT node_code,measurement,inserted_at,port FROM signals WHERE node_code='".db_escape($id)."' && DATE(inserted_at) <= DATE('".db_escape($data2)."') && DATE(inserted_at)>DATE('".db_escape($data1)."')";
			
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				
				$measurement=$rowData1['measurement'];
				$inserted_at=$rowData1['inserted_at'];
				$port_name=$rowData1['port'];
					
				$resultString.=$measurement.'#'.$inserted_at.'#'.$port_name;
				
				// handle the other rows of the result
				
				while($rowData1=mysqli_fetch_array($ris1))
				{
					
					$measurement=$rowData1['measurement'];
					$inserted_at=$rowData1['inserted_at'];
					$port_name=$rowData1['port'];
					
					$resultString.=';'.$measurement.'#'.$inserted_at.'#'.$port_name;

				}
			}
			
			
			echo $resultString;
	?>						