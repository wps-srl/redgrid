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


			$resultString="";
			
			$query1="select  e.event_id, state from events e join rules a on e.id_rule = a.id where ref_node='".db_escape($id)."'  order by event_id desc limit 0,1";
			
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
			
				if($rowData1['state']=='on'){
				
				$event_id=$rowData1['event_id'];
				
					
				$resultString.=$event_id;
				
				// handle the other rows of the result
				
				while($rowData1=mysqli_fetch_array($ris1))
				{
					
					$event_id=$rowData1['event_id'];
					
					$resultString.=';'.$event_id;

				}
				}
			}
			
			
			echo $resultString;
			
	
	?>						
