  <?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";
	?>

    <?php
			
			/////////////////////////////////////////////////////////////////////////////
			//returns the events generated in the given time range
			/////////////////////////////////////////////////////////////////////////////
			
			//$data='2015-07-08 00:00:00.000000';
			// first date of the range
			$data=$_GET["dat"];

			//$data2='2015-07-23 23:50:00.000000';
			// second date of the range
			$data2=$_GET["dat2"];

			$ids=$_GET["ids"];

			$resultString="";

 
			
			$query1="SELECT e.event_id,e.event_type,e.content,e.inserted_at FROM events e join rules a on e.id_rule = a.id WHERE ref_node in('' ";

			$idArray=explode("|",$ids);
	
			for($a=0;$a<count($idArray)-1;$a++){
				$query1.=",";
				$query1.="'".db_escape($idArray[$a])."'";
			}
			$query1.= ") and inserted_at <= '".db_escape($data2)."' && inserted_at >= '".db_escape($data)."' ORDER BY inserted_at ";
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
				$num = mysqli_num_rows($ris1);
				if ($num == 1) {
					$resultString.=";";
				}
				

				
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