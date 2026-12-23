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
			
			$id=$_GET["id"];
			
			// first date of the range
			$data=$_GET["from"];

			
			// second date of the range
			$data2=$_GET["to"];
			

			$resultString="";
			
			$query1="SELECT e.event_id,e.event_type,e.content,e.inserted_at FROM events e join rules a on e.id_rule=a.id WHERE ref_node='".db_escape($id)."' and inserted_at <= '".db_escape($data2)." 23:59:59' and inserted_at >= '".db_escape($data)."' ORDER BY inserted_at DESC ";
			//echo $query1; 
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				
				$content=$rowData1['content'];
				$inserted_at=$rowData1['inserted_at'];
				$kind=$rowData1['event_type'];
				$id=$rowData1['event_id'];
					
				$resultString.=$id.'#'.$kind.'#'.$inserted_at.'#'.$content;
				
				// handle the other rows of the result
				
				while($rowData1=mysqli_fetch_array($ris1))
				{
					
					$content=$rowData1['content'];
					$inserted_at=$rowData1['inserted_at'];
					$kind=$rowData1['event_type'];
					$id=$rowData1['event_id'];
					
					$resultString.=';'.$id.'#'.$kind.'#'.$inserted_at.'#'.$content;

				}
			}
			
			
			echo $resultString;
			
	
	?>						
