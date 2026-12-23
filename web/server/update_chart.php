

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
							// case in which the request comes from report.js
							if(isset($_GET["dat"]))
							{
							   
								$data=$_GET["dat"];
								//echo $data;
								$temp=explode("/",$data);
								$timeStamp = mktime(0,0,0,date_part($temp,1),date_part($temp,0),date_part($temp,2));
							
							}
							//request made by home.php or report.js
							else
							{

								$data = date('H,i,s,n,j,Y', time());
								$temp=explode(",",$data);	
								$timeStamp = mktime(date_part($temp,0),date_part($temp,1),date_part($temp,2),date_part($temp,3),date_part($temp,4),date_part($temp,5));
								
							}
							
							update($timeStamp);
							
					break;
					
					case 2:
							
							$data=$_GET["dat"];
							$temp=explode("/",$data);
							$timeStamp = mktime(0,0,0,date_part($temp,0),1,date_part($temp,1));
							
							updateMonth($timeStamp);
					
					break;
					
					case 3:
							
							$data=$_GET["dat"];
							$timeStamp = mktime(0,0,0,1,1,date_part($data));
							updateYear($timeStamp);
					
					break;
					
					case 4:
							
							$data=$_GET["dat"];
							$temp=explode("/",$data);
							$timeStamp = mktime(0,0,0,date_part($temp,1),date_part($temp,0),date_part($temp,2));
								
							$data2=$_GET["dat2"];
							$temp2=explode("/",$data2);
							$timeStamp2 = mktime(0,0,0,date_part($temp2,1),date_part($temp2,0),date_part($temp2,2));
								
							updateInterval($timeStamp,$timeStamp2);
					
					break;
				
				}

			}
			
	  // updates the chart when searching by day
      function update($timeS)
	  {
		global $conn;
		//$timeStamp=mktime(time());
		$day= date("d",$timeS);
		$month= date("m",$timeS);
		$year= date("Y",$timeS);

		$query1="SELECT date_format(inserted_at,'%Y:%m:%d %H:%i:%S') inserted_at FROM signals";
		
		$ris1=mysqli_query($conn,$query1) or die ('query1 failed');									
		
		$cont00=0; $cont01=0; $cont02=0; $cont03=0;$cont04=0;$cont05=0;$cont06=0;$cont07=0;$cont08=0;$cont09=0;$cont10=0;$cont11=0;$cont12=0;$cont13=0;$cont14=0;$cont15=0;$cont16=0;$cont17=0;$cont18=0;$cont19=0;$cont20=0;$cont21=0;$cont22=0;$cont23=0;			
		$all=0;
		
		while($rowData1=mysqli_fetch_array($ris1))
		{
			$data=$rowData1['inserted_at'];
			//echo $data,'<br><br>';
			$array=explode(":", $data);
			$array2=explode(" ", $array[2]);
			
				
			//select the results with the date given as parameter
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

		
				//string with the data to show in the chart
				
				$tempD='';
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
				
				
		echo $tempD;	
	}	
	
	// updates the chart when searching by day
    function updateMonth($timeS)
	{
	
		global $conn;
		$month= date("m",$timeS);
		$year= date("Y",$timeS);
			
		$query1="SELECT date_format(inserted_at,'%Y:%m:%d %H:%i:%S') inserted_at FROM signals";
		$ris1=mysqli_query($conn,$query1) or die ('query1 failed');	
		$cont00=0; $cont01=0; $cont02=0; $cont03=0;$cont04=0;$cont05=0;$cont06=0;$cont07=0;$cont08=0;$cont09=0;$cont10=0;$cont11=0;$cont12=0;$cont13=0;$cont14=0;$cont15=0;$cont16=0;$cont17=0;$cont18=0;$cont19=0;$cont20=0;$cont21=0;$cont22=0;$cont23=0;$cont24=0;$cont25=0;$cont26=0;$cont27=0;$cont28=0;$cont29=0;$cont30=0;$cont31=0;			
		while($rowData1=mysqli_fetch_array($ris1))
		{
			$data=$rowData1['inserted_at'];
			//echo $data,'<br>';
			$array=explode(" ", $data);
			$array2=explode(":", $array[0]);
			//echo $array2[0],'<br>',$array2[1],$array2[2],'<br>','<br>';
			
			//select the results with the date given as parameter
			if($array2[0]== $year && $array2[1]== $month)
			{			
				switch ($array2[2]) 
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
	
			}
		}
		
						//string with the data to show in the chart
				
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
				$tempD.=',';
				$tempD.=$cont24;
				$tempD.=',';
				$tempD.=$cont25;
				$tempD.=',';
				$tempD.=$cont26;
				$tempD.=',';
				$tempD.=$cont27;
				$tempD.=',';
				$tempD.=$cont28;
				$tempD.=',';
				$tempD.=$cont29;
				$tempD.=',';
				$tempD.=$cont30;
				$tempD.=',';
				$tempD.=$cont31;
				$tempD.=']';
				
				echo $tempD;
		
		//echo $month,'<br>',$year,'<br>';
	
		//$tempD='data:[1,2,2,4,6,6,5,7,8,9,6,2,9,8,4,9,2,3,5,6,1,9,9,3,1,8,6,4,2,4,6,9';
		//$tempD.=']';
		//echo $tempD;
	}  
	

	
	
	function updateYear($timeS)
	{
		global $conn;		
		$year= date("Y",$timeS);
			
		$query1="SELECT date_format(inserted_at,'%Y:%m:%d %H:%i:%S') inserted_at FROM signals";
		$ris1=mysqli_query($conn,$query1) or die ('query1 failed');	
		$cont00=0; $cont01=0; $cont02=0; $cont03=0;$cont04=0;$cont05=0;$cont06=0;$cont07=0;$cont08=0;$cont09=0;$cont10=0;$cont11=0;$cont12=0;
		while($rowData1=mysqli_fetch_array($ris1))
		{
			$data=$rowData1['inserted_at'];
			//echo $data,'<br>';
			$array=explode(" ", $data);
			$array2=explode(":", $array[0]);
			//echo $array2[0],'<br>',$array2[1],$array2[2],'<br>','<br>';
			
			//select the results with the date given as parameter
			if($array2[0]== $year)
			{			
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
											
				}
	
			}
		}
		
						//string with the data to show in the chart
				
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
				$tempD.=']';
				
				echo $tempD;
	
	}

	function updateInterval($timeS,$timeS2)
	{
	
		global $conn;
		//$timeStamp=mktime(time());
		$day= date("d",$timeS);
		$month= date("m",$timeS);
		$year= date("Y",$timeS);
		
		$day2= date("d",$timeS2);
		$month2= date("m",$timeS2);
		$year2= date("Y",$timeS2);
		
		$data1="".$year2.":".$month.":".$day."";
		$data2="".$year2.":".$month2.":".$day2."";
		
		$query1="SELECT date_format(inserted_at,'%Y:%m:%d %H:%i:%S') inserted_at FROM signals Where inserted_at<=date('".db_escape($data2)."') && inserted_at>date('".db_escape($data1)."')";
		//echo $query1,'<BR>';
		$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
		
		$cont00=0; $cont01=0; $cont02=0; $cont03=0;$cont04=0;$cont05=0;$cont06=0;$cont07=0;$cont08=0;$cont09=0;$cont10=0;$cont11=0;$cont12=0;$cont13=0;$cont14=0;$cont15=0;$cont16=0;$cont17=0;$cont18=0;$cont19=0;$cont20=0;$cont21=0;$cont22=0;$cont23=0;			
		$all=0;
		
		while($rowData1=mysqli_fetch_array($ris1))
		{
			$data=$rowData1['inserted_at'];
			//echo $data,'<br>';
			$array=explode(" ", $data);
			$array2=explode(":", $array[1]);
			//echo $array2[0],'<br>',$array2[1],$array2[2],'<br>','<br>';
			
			//select the results with the date given as parameter
	
				switch ($array2[0]) 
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
		
						//string with the data to show in the chart
				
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
		
		//echo $month,'<br>',$year,'<br>';
	
		//$tempD='data:[1,2,2,4,6,6,5,7,8,9,6,2,9,8,4,9,2,3,5,6,1,9,9,3,1,8,6,4,2,4,6,9';
		//$tempD.=']';
		//echo $tempD;
	}  	
?>						

