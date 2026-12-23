<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
	require_once __DIR__ . "/../server/db_connection.php";
	require_administrator();
				
	 
    	$name = $_GET['name'];
	$email = $_GET['email'];
	$tel = $_GET['telNumber'];		         
	$sAvailability = $_GET['sAvailability']; 
	$eAvailability = $_GET['eAvailability'];
	$dayWeek=$_GET['dayWeek'];
	$status=$_GET['status'];
	$info = $_GET['info'];
       $alarms = $_GET['alarms'];
       $maintenances = $_GET['man'];		
	$module = $_GET['module'];	
	$update = $_GET['update'];
			
		
	if($update==1)
	{
		$query="update event_users set name='".db_escape($name)."',email='".db_escape($email)."',telNumber='".db_escape($tel)."',sAvailability='".db_escape($sAvailability)."',eAvailability='".db_escape($eAvailability)."',
						    dayWeek='".db_escape($dayWeek)."',status='".db_escape($status)."',info='".db_escape($info)."', alarms='".db_escape($alarms)."',maintenances='".db_escape($maintenances)."', module='".db_escape($module)."'  
			where email='".db_escape($email)."'";
		$result = mysqli_query($conn,$query) or die(mysqli_error($conn));

	}
	else
	{
	
		$query="insert into event_users(name,email,telNumber,sAvailability,eAvailability,dayWeek,status,info,alarms,maintenances,module)
			 values
			 ('".db_escape($name)."','".db_escape($email)."','".db_escape($tel)."','".db_escape($sAvailability)."','".db_escape($eAvailability)."','".db_escape($dayWeek)."','".db_escape($status)."','".db_escape($info)."','".db_escape($alarms)."','".db_escape($maintenances)."','".db_escape($module)."')";
		$result = mysqli_query($conn,$query) or die(mysqli_error($conn));

	}

	echo $result;

			
	
	?>						