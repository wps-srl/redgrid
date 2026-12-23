<?php require_once __DIR__ . "/server/auth.php"; ?>
<!DOCTYPE html>


<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

	//include("server/db_connection.php");
	//include("server/query_addRules.php");
?>


<html>
  <head>
	
	 <!-- commented out, helps to make bootstrap non-responsive -->
     <meta name="viewport" content="initial-scale=1.0, user-scalable=no" />
	 
	
	 <script src="plugins/jQuery/jQuery-2.1.4.min.js"></script>
     <script src="plugins/jQueryUI/jquery-ui-1.10.3.js" type="text/javascript"></script>
     <script src="plugins/jQueryUI/jquery-ui-1.10.3.min.js" type="text/javascript"></script>
	

	 <script src="js/addRules.js"></script>


	<meta charset="UTF-8">
    <title>redGrid | Commands</title>
    <meta content='width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no' name='viewport'>
    <!-- Bootstrap 3.3.4 -->
    <link href="bootstrap/css/bootstrap.min.css" rel="stylesheet" type="text/css" />
	
	<!--overlay-->
	<link href="css/overlay.css" rel="stylesheet" type="text/css"/>
	
	<!-- table-->
	<link href="plugins/datatables/dataTables.bootstrap.css" rel="stylesheet" type="text/css" />
	
    <!-- Font Awesome Icons -->
    <link href="plugins/font-awesome-4.4.0/css/font-awesome.min.css" rel="stylesheet" type="text/css" />
	
    
	<!-- Ionicons -->
	<link href="plugins/ionicons/css/ionicons.min.css" rel="stylesheet" type="text/css"/>
    
	<!-- Theme style -->
    <link href="dist/css/AdminLTE.min.css" rel="stylesheet" type="text/css" />
    <!-- AdminLTE Skins. We have chosen the skin-blue for this starter
          page. However, you can choose any other skin. Make sure you
          apply the skin class to the body tag so the changes take effect.
    -->
    <link href="dist/css/skins/skin-red.min.css" rel="stylesheet" type="text/css" />

	
	<!--on/off and validity-->
	<link href="css/jquery.weekLine.css" rel="stylesheet" type="text/css"/>
    <link href="css/jquery.weekLine-white.css" rel="stylesheet" type="text/css"/>
    <link href="css/cleanslate.css" rel="stylesheet" type="text/css"/>

    <link href="css/bootstrap-toggle.min.css" rel="stylesheet" type="text/css"/>
    <script src="js/bootstrap-toggle.min.js" type="text/javascript"></script>
	
<style>
.ui-draggable-dragging{ z-index:1000;}
</style>

    <!-- makes bootstrap non-responsive -->
	<!--<link href="css/nonResponsive.css" rel="stylesheet" media="screen">-->


    <!-- HTML5 Shim and Respond.js IE8 support of HTML5 elements and media queries -->
    <!-- WARNING: Respond.js doesn't work if you view the page via file:// -->
    <!--[if lt IE 9]>
        <script src="https://oss.maxcdn.com/html5shiv/3.7.2/html5shiv.min.js"></script>
        <script src="https://oss.maxcdn.com/respond/1.4.2/respond.min.js"></script>
    <![endif]-->
	
	
	
	
  </head>
  <!--
  BODY TAG OPTIONS:
  =================
  Apply one or more of the following classes to get the
  desired effect
  |---------------------------------------------------------|
  | SKINS         | skin-blue                               |
  |               | skin-black                              |
  |               | skin-purple                             |
  |               | skin-yellow                             |
  |               | skin-red                                |
  |               | skin-green                              |
  |---------------------------------------------------------|
  |LAYOUT OPTIONS | fixed                                   |
  |               | layout-boxed                            |
  |               | layout-top-nav                          |
  |               | sidebar-collapse                        |
  |               | sidebar-mini                            |
  |---------------------------------------------------------|
  -->
  <body class="skin-red sidebar-mini">
   <div class="wrapper">

      <!-- Main Header -->
      <header class="main-header">

        <!-- Logo -->
        <a href="home.php" class="logo">
          <!-- mini logo for sidebar mini 50x50 pixels -->
          <span class="logo-mini">r<b>G</b></span>
          <!-- logo for regular state and mobile devices -->
          <span class="logo-lg">red<b>Grid</b></span>
        </a>

          <nav class="navbar navbar-static-top" role="navigation">
          <!-- Sidebar toggle button-->
          <a href="#" class="sidebar-toggle" data-toggle="offcanvas" role="button">
            <span class="sr-only">Toggle navigation</span>
          </a>
          <!-- Navbar Right Menu -->
          <div class="navbar-custom-menu" >
            <ul class="nav navbar-nav" >
              
			  
              <!-- Notifications Menu -->
              <li class="dropdown notifications-menu" style="display: none;">
                <!-- Menu toggle button -->
                <a href="#" class="dropdown-toggle" data-toggle="dropdown">
                  <i class="fa fa-bell-o"></i>
                  <span class="label label-warning">10</span>
                </a>
                <ul class="dropdown-menu">
                  <li class="header">You have 10 notifications</li>
                  <li>
                    <!-- Inner Menu: contains the notifications -->
                    <ul class="menu">
                      <li><!-- start notification -->
                        <a href="#">
                          <i class="fa fa-users text-aqua"></i> 5 new members joined today
                        </a>
                      </li><!-- end notification -->
                    </ul>
                  </li>
                  <li class="footer"><a href="#">View all</a></li>
                </ul>
              </li>
			  
			  
              <!-- Tasks Menu -->
              <li class="dropdown tasks-menu" style="display: none;">
                <!-- Menu Toggle Button -->
                <a href="#" class="dropdown-toggle" data-toggle="dropdown">
                  <i class="fa fa-flag-o"></i>
                  <span class="label label-danger">9</span>
                </a>
                <ul class="dropdown-menu">
                  <li class="header">You have 9 tasks</li>
                  <li>
                    <!-- Inner menu: contains the tasks -->
                    <ul class="menu">
                      <li><!-- Task item -->
                        <a href="#">
                          <!-- Task title and progress text -->
                          <h3>
                            Design some buttons
                            <small class="pull-right">20%</small>
                          </h3>
                          <!-- The progress bar -->
                          <div class="progress xs">
                            <!-- Change the css width attribute to simulate progress -->
                            <div class="progress-bar progress-bar-aqua" style="width: 20%" role="progressbar" aria-valuenow="20" aria-valuemin="0" aria-valuemax="100">
                              <span class="sr-only">20% Complete</span>
                            </div>
                          </div>
                        </a>
                      </li><!-- end task item -->
                    </ul>
                  </li>
                  <li class="footer">
                    <a href="#">View all tasks</a>
                  </li>
                </ul>
              </li>
			  
			  
              <!-- User Account Menu -->
              <li class="dropdown user user-menu">
                <!-- Menu Toggle Button -->
                <a href="#" class="dropdown-toggle" data-toggle="dropdown">
                  <!-- The user image in the navbar-->
                  <img src="img/user.svg" class="user-image" alt="User Image"/>
                  <!-- hidden-xs hides the username on small devices so only the image appears. -->
                  <span class="hidden-xs"><?php echo html($_SESSION['nickname']); ?></span>
                </a>
                <ul class="dropdown-menu">
                  <!-- The user image in the menu -->
                  <li class="user-header">
                    <img src="img/user.svg" class="img-circle" alt="User Image" />
                    <p>
                      <?php echo html($_SESSION['nickname']); ?> <br> <?php echo html($_SESSION['userType']); ?>
                    </p>
                  </li>
                  
				  <!-- Menu Body -->
                  <li class="user-body" style="display: none;">
                    <div class="col-xs-4 text-center">
                      <a href="#">Followers</a>
                    </div>
                    <div class="col-xs-4 text-center">
                      <a href="#">Sales</a>
                    </div>
                    <div class="col-xs-4 text-center">
                      <a href="#">Friends</a>
                    </div>
                  </li>
                  
				  <!-- Menu Footer-->
                 <li class="user-footer">
                    <div class="pull-left">
                      <a href="profile.php" class="btn btn-default btn-flat">Profile</a>
                    </div>
                    <div class="pull-right">
                      <a href="server/logout.php" class="btn btn-default btn-flat">Log out</a>
                    </div>
                  </li>
                </ul>
              </li>
			  
			  
              <!-- Control Sidebar Toggle Button  -->
			  <!-- Right bar  -->
			  <!-- remove display:none to show it  -->
			  
              <li>
                <a href="#" data-toggle="control-sidebar" style="display: none;"><i class="fa fa-gears" ></i></a>
              </li>
			  
			  
            </ul>
          </div>
        </nav>
      </header>
     <!-- *************************************************
           left bar content -->
      <aside class="main-sidebar">

        <!-- sidebar: style can be found in sidebar.less -->
        <section class="sidebar">

          <!-- Sidebar user panel (optional) -->
          <div class="user-panel">
            <div class="pull-left image">
              <img src="img/user.svg" class="img-circle" alt="User Image" />
            </div>
            <div class="pull-left info">
              <p><?php echo html($_SESSION['nickname']); ?></p>
              <!-- Status -->
              <a href="#"><i class="fa fa-circle text-success"></i> Online</a>
            </div>
          </div>

          <!-- search form (Optional) -->
          <form action="#" method="get" class="sidebar-form">
           
          </form>
          <!-- /.search form -->

          <!-- Sidebar Menu -->
         <?php include("menu.php"); ?>
        </section>
        <!-- /.sidebar -->
      </aside>

      <!-- Content Wrapper. Contains page content -->
    <div class="content-wrapper">
		
		 <section class="content-header">
          <h1 class="fa fa-gears">
		  <?php
				$name=html(isset($_GET['name']) ? $_GET['name'] : '');
				 echo "&nbsp Rule management ".$name;
		  ?>
          </h1>
		  <ol class="breadcrumb">
              <li><a href="home.php"><i class="fa fa-dashboard"></i> Home </a></li>
			   <li><a href="rules.php"><i class="fa fa-dashboard"></i> Rules </a></li>
			  <li class="active">Here</li>
          </ol>

        </section>
        
        
        <!-- Main content -->
           <section class="content">
                    <div class="row">
                        <!--RULES-->
                        <div class="col-sm-9">
                            <div class="box box-primary">
								
								 <div class="box-header with-border bg-gray">
									<i class="fa fa-list-ol"></i>
									<h4 class="box-title">&nbsp Condition list</h4>
									<div style="float: right;">
                                        <input type="checkbox"  id="toogleList" data-toggle="toggle" data-size="mini">
                                    </div>
                                 </div>
							
                            
							<div class="row" id="divRow1" style="margin-top:30px; margin-left:15px;">
									
									<!--row numbering-->
									<div class="col-md-1">
										<h4 class="box-title text-blue text-bold">1.</h4>
									</div>
									
									<!--FIRST ELEMENT row1-->
									<div class="col-md-4">
										
										 <div id="divElement1Row1" class="small-box bg-aqua-gradient" style="padding:5px; max-width:250px"><center><h4> Node name</h4></center></div>
									</div>  
									<!--SECOND ELEMENT row1-->
									<div class="col-md-3">
										<div id="divOperator1" class="small-box bg-yellow-gradient" style="padding:5px; width: 100px; "><center><h4>operator</h4></center></div> 
									</div>  
									<!--THIRD ELEMENT row1-->
									<div class="col-md-3">
										<div id="divElement3Row1" style="display: inline; width: 90px; height: 90px;">
											<canvas width="50" height="50"></canvas>
											<input id="input1" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;" >
										</div>                                
									</div>  
									<!--closing X-->
									<div class="col-md-1">
										 <a href="javascript:testValue(1);" id="closing1" class="closeOverlay" style="padding:20px; float:left;" hidden> X </a>
									</div>
								
                            </div>
                            
                            <div class="row" id="divRow2" style="opacity: 0.3; margin-left:15px;">
									
									
								<div class="col-md-1">
											<h4 class="box-title text-blue text-bold">2.</h4>
									</div>
									
                                <!--FIRST ELEMENT row2-->
                                <div class="col-md-4">
                                    <div id="divElement1Row2" class="small-box bg-aqua-gradient" style="padding:5px; max-width:250px"><center><h4>Node name</h4></center></div>
                                </div>  
                                <!--SECOND ELEMENT row2-->
                                <div class="col-md-3">
                                    <div id="divOperator2" class="small-box bg-yellow-gradient" style="padding:5px; width: 100px;"><center><center><h4>operator</h4></center></center></div> 
                                </div>  
                                <!--THIRD ELEMENT row2-->
                                <div class="col-md-3">
                                    <div id="divElement3Row2" style="display: inline; width: 90px; height: 90px;">
                                        <canvas width="50" height="50"></canvas>
                                        <input id="input2" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;">
                                    </div>
                                </div>  
								<div class="col-md-1">
										 <a href="javascript:testValue(2);" id="closing2" class="closeOverlay" style="padding:20px; float:left;" hidden> X </a>
									</div>
                            </div>
                            
                            <div class="row" id="divRow3" style="opacity: 0.3; margin-left:15px;">
							
								<div class="col-md-1">
											<h4 class="box-title text-blue text-bold">3.</h4>
									</div>
							
                                <!--FIRST ELEMENT row3-->
                                <div class="col-md-4">
                                    <div id="divElement1Row3" class="small-box bg-aqua-gradient" style="padding:5px; max-width:250px"><center><h4>Node name</h4></center></div>
                                </div>  
                                <!--SECOND ELEMENT row3-->
                                <div class="col-md-3">
                                    <div id="divOperator3" class="small-box bg-yellow-gradient" style="padding:5px; width: 100px;"><center><h4>operator</h4></center></div> 
                                </div>  
                                <!--THIRD ELEMENT row3-->
                                <div class="col-md-3">
                                    <div id="divElement3Row3" style="display: inline; width: 90px; height: 90px;">
                                        <canvas width="50" height="50"></canvas><input id="input3" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;">
                                    </div>                 
                                </div>  
								<div class="col-md-1">
										 <a href="javascript:testValue(3);" id="closing3" class="closeOverlay" style="padding:20px; float:left;" hidden> X </a>
									</div>
                            </div>
                            
                            <div class="row" id="divRow4" style="opacity: 0.3; margin-left:15px;">
							
								<div class="col-md-1">
											<h4 class="box-title text-blue text-bold">4.</h4>
								</div>
                                <!--FIRST ELEMENT row4-->
                                <div class="col-md-4">
                                    <div id="divElement1Row4" class="small-box bg-aqua-gradient" style="padding:5px; max-width:250px"><center><h4>Node name</h4></center></div>
                                </div>  
                                <!--SECOND ELEMENT row4-->
                                <div class="col-md-3">
                                    <div id="divOperator4" class="small-box bg-yellow-gradient" style="padding:5px; width: 100px;"><center><h4>operator</h4></center></div> 
                                </div>  
                                <!--THIRD ELEMENT row4-->
                                <div class="col-md-3">
                                    <div id="divElement3Row4" style="display: inline; width: 90px; height: 90px;">
                                        <canvas width="50" height="50"></canvas><input id="input4" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;">
                                    </div>  
                                </div>  
								<div class="col-md-1">
										 <a href="javascript:testValue(4);" id="closing4" class="closeOverlay" style="padding:20px; float:left;" hidden> X </a>
									</div>
                            </div>
                            
                            <div class="row" id="divRow5" style="opacity: 0.3; margin-left:15px;">
								
								<div class="col-md-1">
											<h4 class="box-title text-blue text-bold">5.</h4>
								</div>	
                                <!--FIRST ELEMENT row5-->
                                <div class="col-md-4">
                                    <div id="divElement1Row5" class="small-box bg-aqua-gradient" style="padding:5px; max-width:250px"><center><h4>Node name</h4></center></div>
                                </div>  
                                <!--SECOND ELEMENT row5-->
                                <div class="col-md-3">
                                    <div id="divOperator5" class="small-box bg-yellow-gradient" style=" padding:5px; width: 100px;"><center><h4>operator</h4></center></div> 
                                </div>  
                                <!--THIRD ELEMENT row5-->
                                <div class="col-md-3">
                                    <div id="divElement3Row5" style="display: inline; width: 90px; height: 90px;">
									<canvas width="50" height="50"></canvas><input id="input5" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;">
									</div>
								</div>
								<div class="col-md-1">
										 <a href="javascript:testValue(5);" id="closing5" class="closeOverlay" style="padding:20px; float:left;" hidden> X </a>
								</div>
								
								
							</div>
							
                            <div class="row" id="divRow6" style="opacity: 0.3; margin-left:15px;">
								<div class="col-md-1">
											<h4 class="box-title text-blue text-bold">6.</h4>
									</div>	
                                <!--FIRST ELEMENT row6-->
                                <div class="col-md-4">
                                    <div id="divElement1Row6" class="small-box bg-aqua-gradient" style="padding:5px; max-width:250px"><center><h4>Node name</h4></center></div>
                                </div>  
                                <!--SECOND ELEMENT row6-->
                                <div class="col-md-3">
                                    <div id="divOperator6" class="small-box bg-yellow-gradient" style="padding:5px; width: 100px;"><center><h4>operator</h4></center></div> 
                                </div>  
                                <!--THIRD ELEMENT row6-->
                                <div class="col-md-3">
                                    <div id="divElement3Row6" style="display: inline; width: 90px; height: 90px;">
									<canvas width="50" height="50"></canvas><input id="input6" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>                                </div>  
								<div class="col-md-1">
										 <a href="javascript:testValue(6);" id="closing6" class="closeOverlay" style="padding:20px; float:left;" hidden> X </a>
									</div>
							</div>
							
                            
                            <div class="row" id="divRow7" style="opacity: 0.3; margin-left:15px;">
								
								<div class="col-md-1">
											<h4 class="box-title text-blue text-bold">7.</h4>
									</div>	
                                <!--FIRST ELEMENT row7-->
                                <div class="col-md-4">
                                    <div id="divElement1Row7" class="small-box bg-aqua-gradient" style="padding:5px; max-width:250px"><center><h4>Node name</h4></center></div>
                                </div>  
                                <!--SECOND ELEMENT row7-->
                                <div class="col-md-3">
                                    <div id="divOperator7" class="small-box bg-yellow-gradient" style="padding:5px; width: 100px;"><center><h4>operator</h4></center></div> 
                                </div>  
                                <!--THIRD ELEMENT row7-->
                                <div class="col-md-3">
                                    <div id="divElement3Row7" style="display: inline; width: 90px; height: 90px;">
									<canvas width="50" height="50"></canvas><input id="input7" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>                               
								</div> 
								<div class="col-md-1">
										 <a href="javascript:testValue(7);" id="closing7" class="closeOverlay" style="padding:20px; float:left;" hidden> X </a>
									</div>
									
                            </div>
                            
                            <div class="row" id="divRow8" style="opacity: 0.3; margin-left:15px;">
							
								<div class="col-md-1">
											<h4 class="box-title text-blue text-bold">8.</h4>
									</div>
                                <!--FIRST ELEMENT row8-->
                                <div class="col-md-4">
                                    <div id="divElement1Row8" class="small-box bg-aqua-gradient" style="padding:5px; max-width:250px"><center><h4>Node name</h4></center></div>
                                </div>  
                                <!--SECOND ELEMENT row8-->
                                <div class="col-md-3">
                                    <div id="divOperator8" class="small-box bg-yellow-gradient" style="padding:5px; width: 100px;"><center><h4>operator</h4></center></div> 
                                </div>  
                                <!--THIRD ELEMENT row8-->
                                <div class="col-md-3">
                                    <div id="divElement3Row8" style="display: inline; width: 90px; height: 90px;">
										<canvas width="50" height="50"></canvas><input id="input8" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;">
									</div>
								</div>  
								<div class="col-md-1">
										 <a href="javascript:testValue(8);" id="closing8" class="closeOverlay" style="padding:20px; float:left;" hidden> X </a>
									</div>
                            </div>
							
							<div class="row" id="divMan" style="opacity: 0.3; margin-left:15px;">
							    
								<div class="col-md-1">
								
									
								</div>
							
								<div class="col-md-7">
								
									<h4 class="box-title text-blue text-bold">enter how many seconds the condition must hold:</h4>
								
								</div>
								
								<div class="col-md-3">
                                    <div id="divElementMan" style="display: inline; width: 90px; height: 90px;">
										<canvas width="50" height="50"></canvas><input id="inputMan" type="text" class="knob" value="5" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;">
									</div>
								</div>  
								
								<div class="col-md-1">
								
									
									
								</div>
									
							</div>
                            
                           </div> 
                            
                            <!--Action-->
                            <div class="box box-info">
							
							 <div class="box-header with-border bg-info">
									<i class="fa fa-caret-square-o-down"></i>
									<h4 class="box-title">&nbsp Actuation</h4>
									 <div style="float: right;">
                                            <input type="checkbox" id="toogleAction" data-toggle="toggle" data-size="mini">
                                        </div>
                                 </div>
								
						
							<div class="row" >
								
								<div class="col-sm-1">
								
								</div>
								
									<div class="direct-chat-messages" style="height:110px;">
                                        <div id="divRowAct" class="box-body">

                                            <!--FIRST ELEMENT row9-->
                                            <div class="col-sm-4">
                                                <div id="divElement1Row9" class="small-box bg-red" style=" padding:5px"><center><center><h4 class="box-title text-white text-bold">Actuator</h4></center></center>
                                                </div>
                                            </div>
                                            <!--SECOND ELEMENT row9-->
                                            <div class="col-sm-3">
                                                <div id="divOperator9" class="small-box bg-green" style="padding:5px;"><center><h4 class="box-title text-white text-bold">=</h4></center></div> 
                                            </div>  
                                            <!--THIRD ELEMENT row9-->            
                                            <div class="col-sm-4">
                                                <div id="divElement3Row9" style="display: inline; width: 90px; height: 90px;">
                                                    <canvas width="50" height="50"></canvas><input id="input9" type="text" class="knob" value="0" data-max="1000" data-width="65" data-height="65" data-fgcolor="red" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>
                                            </div>  
                                        </div>
                                    </div>  
								
								<div class="col-sm-1">
								 
								</div>
                            </div>
							
							<div class="row" id="divManAtt" style="opacity: 0.3; margin-left:15px;">
							    
								<div class="col-sm-1">
					
								</div>
							
								<div class="col-sm-6">
								
									<h4 class="box-title text-blue text-bold">enter how many seconds the actuation is kept:</h4>
								
								</div>
								
								<div class="col-sm-3">
                                    <div id="divElementManAtt" style="display: inline; width: 90px; height: 90px;">
										<canvas width="60" height="60"></canvas><input id="inputManAtt" type="text" class="knob" value="5" data-max="1000" data-width="55" data-height="55" data-fgcolor="red" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;">
									</div>
								</div>  
								
								<div class="col-sm-1">
					
								</div>
									
							</div>
                          </div>
						  
						  <!--Alarm-->
                            <div class="row" style="margin-right: 1px; margin-left:1px;">
                                <div class="box box-primary direct-chat direct-chat-warning">

                                    <div class="box-header with-border bg-gray"><i class="fa fa-bell"></i>
                                        <h3 class="box-title text-blue text-bold">&nbsp; Alarm</h3>
                                        <div style="float: right;" id="console-event">
                                            <input type="checkbox" id="toggleAlarm"  data-toggle="toggle" data-size="mini">
                                        </div>
                                    </div>

                                    <div class="direct-chat-messages" style="height:100px;">
                                        <div class="box-body">
                                            <p id="ul1" class="products-list product-list-in-box">
                                                <!--input-->
                                            <div class="form-group">
                                                <label>Send alarms to:</label><button id="btnOverlayEmail" disabled class="btn btn-group btn-default" style="float:right"><i class="fa fa-search "></i></button>
                                                <input id="sendUsers" type="text" disabled="true" class="form-control" placeholder="Enter the email address of the recipients  (example: john@example.org, jane@example.org)" />
                                            </div>
                                            </p>
                                        </div><!-- /.box-body -->
                                    </div>
									
									 <div class="direct-chat-warning" style="height:120px;">
                                        <div class="box-body">
                                            <p id="alarmText" class="products-list product-list-in-box">
                                                <!--input-->
                                            <div class="form-group" style="margin-left:10px; margin-right:10px;">
                                                <label>Messages:</label>
                                                <input id="alarmTextField" type="text" disabled="true" class="form-control" placeholder="Enter the alarm text" />
												<input id="alarmClearedTextField" style="margin-top:10px;" "type="text" disabled="true" class="form-control" placeholder="Insert il text dell'alarm text to show when cleared, for'alarm" />
                                            </div>
                                            </p>
                                        </div><!-- /.box-body -->
                                    </div>

                                </div>

                            </div>  
							
							
                           
							
						 <div class="box box-primary" >
								
								<div class="box-header bg-gray" >
									<i class="fa fa-gears"></i>
									<h4 class="box-title">Command:</h4>
									<div style="float: right; display:none;">
                                        <a id="btnSendCommand2" data-toggle="tooltip" data-original-title="Save" class="btn btn-default btn bg-green-gradient"><i class="glyphicon glyphicon-floppy-disk" > Create rule</i></a>
                                    </div>
								</div>	
							<div class="row" style="padding:15px;">
								
										<div class="col-sm-12">
								
												<div class="box-body" id="commandString">
											
													<h3><b>If:</b></h3>
												</div>
												
										</div>
							
                            </div>
							
							<div class="row" style="padding: 15px;">
									 
										<div class="col-sm-6">
										
											<div class="form-group" style="margin-left:5%;">
													<label class="control-label" for="inputSuccess">
													
														enter the command name:
													
													</label>
													
													<input type="text" class="form-control" id="commandInput" placeholder="Enter ..." style="max-width:250px;" >
											</div>
										
										</div>
										<div class="col-sm-6">
										
											<center><button id="btnSendCommand" class="btn btn-block btn-primary" style="max-width:200px; margin-top:3%;"><h4>Save command</h4></button></center>
										
										</div>
									</div>
                        </div>
						
						
						
						
						
                    
						</div>  
                        
                        <!--SCROLL COLUMN-->
                        <div class="col-sm-3">
                            <!--DRAG AND DROP nodes-->
                            <div class="row" style="margin-right: 1px;">
                                <div class="box box-info direct-chat direct-chat-warning">
          
										<div class="box-header with-border bg-info">
											<i class="fa fa-random"></i>
											<h3 class="box-title">&nbsp; Network nodes</h3>
										</div>

									   <div class="direct-chat-messages" style="height:260px;">
									   <div class="box-body">
										  <p id="ul1" class="products-list product-list-in-box">
                                                <center id="ul11"></center>
										  </p>
										</div><!-- /.box-body -->
										</div>

                              </div>
                                    
                            </div>   
                            
                            <!--DRAG AND DROP LOGICAL OPERATORS-->
                            <div class="row" style="margin-right: 1px;">
                                <div class="box box-warning direct-chat direct-chat-warning" >
          
										<div class="box-header with-border bg-warning">
											<i class="fa fa-calculator"></i>
										   <h3 class="box-title">&nbsp; Operators</h3>
										</div>

										<div class="direct-chat-messages" style="height:320px;">
											   <div class="box-body" style="padding:15px;" >
											   
													<p id="ulop" class="products-list product-list-in-box">
														<!--<center id="ulop"></center>-->
													</p>
											   
											   <!--
													<div class="row" >
														<div class="col-sm-6">
														
															<center><div name=">" id="Operator1" class="small-box bg-yellow-gradient ui-widget-content operators " style="padding:5px; width: 100px;"><center><h4>></h4></center></div></center>
														
														</div>
										
														<div class="col-sm-6">
														
														 <center><div name="<" id="Operator2" class="small-box bg-yellow-gradient ui-widget-content operators " style="padding:5px; width: 100px;"><center><h4><</h4></center></div> </center>
														
														</div>
													</div>
													
													-->
											
												</div><!-- /.box-body -->
										</div>
                                </div>
                                    
                            </div> 
                            
                            <!--ACTUATORS-->
                            <div class="row" style="margin-right: 1px;">
                                <div class="box box-danger direct-chat direct-chat-warning">
          
                                <div class="box-header bg-danger">
									<i class="fa fa-bolt"></i>
									<h3 class="box-title">&nbsp; Actuators</h3>
                                </div>

                               <div class="direct-chat-messages" style="height:280px;">
                               <div class="box-body">
                                  <p id="ul3" class="products-list product-list-in-box">
                                     <center id="ul33"></center>
                                  </p>
                                </div><!-- /.box-body -->
                                </div>

                              </div>
                                    
                            </div> 
							
							
							<!--DRAG AND DROP validity-->
                            <div class="row" style="margin-right: 1px;">
                                <div class="box box-info direct-chat direct-chat-warning">

                                    <div class="box-header with-border bg-info"><i class="fa fa-calendar"></i>
                                        <h3 class="box-title text-info text-bold">&nbsp; Validità</h3>
                                        <div style="float: right;">
                                            <input type="checkbox" id="toogleValidity" data-toggle="toggle" data-size="mini">
                                        </div>
                                    </div>

                                    <div class="direct-chat-messages" style="height:300px;">
                                        <div class="box-body">
                                            <p id="ul1" class="products-list product-list-in-box">
                                                <!--input-->
                                            <div class="form-group" style="margin-top:15px;">
                                                <label>Start time:</label>
                                                <input id="startHour" disabled="true" type="time" class="form-control" />
                                            </div>

                                            <!--input-->
                                            <div class="form-group" style="margin-top:30px;">
                                                <label>End time:</label>
                                                <input id="endHour" disabled="true" type="time" class="form-control" />
                                            </div>

                                            <div class="form-group" style="margin-top:20px;">
                                                <label>Day of the week:</label>
                                                <span id="weekCal"  class="cleanslate weekDays-white">
                                                </span>
                                            </div>
                                            </p>
                                        </div><!-- /.box-body -->
                                    </div>

                                </div>

                            </div>  
							
							
							
							
							
                            
                        </div>
                    </div>
					
					
						
                </section>
		
		
                    
    </div><!-- /.content-wrapper -->
              
           
              
            

      <!-- Main Footer -->
      <footer class="main-footer">
        <!-- To the right -->
       
        <!-- Default to the left -->
        <strong>Copyright &copy; 2010-2026 <?php include("footer.php") ?>.</strong> Licensed under the <a href="https://eupl.eu/1.2/en/">EUPL-1.2</a>.
      </footer>

   </div><!-- ./wrapper -->
   
   
   
   
     <!--OVERLAY FOR e-mail addresses-->
		<div class="overlay" id="overlay" style="display:none;"></div>
		<div id="box">
			<div class="box box-info">
				<div class="box-header bg-info color-palette">
					
					<h2 class="box-title text-info text-bold">E-mail address selection</h2>
		
				</div>
			
				<div class="box-body">
						
						<p class="closeOverlay">X</p>

						<div id="divTable">
							
					    </div> 	
		
						
						<center><button id="btnInsertEmail" class="btn btn-default">Insert</button></center>
						
						
				</div> 
				
				
				

			</div>
		</div>
		   
   
 
 
 
 
        <script src="bootstrap/js/bootstrap.min.js" type="text/javascript"></script>
        <!-- DATA TABES SCRIPT -->
        <script src="plugins/datatables/jquery.dataTables.min.js" type="text/javascript"></script>
        <script src="plugins/datatables/dataTables.bootstrap.min.js" type="text/javascript"></script>
        <!-- SlimScroll -->
        <script src="plugins/slimScroll/jquery.slimscroll.min.js" type="text/javascript"></script>
        <!-- FastClick -->
        <script src='plugins/fastclick/fastclick.min.js'></script>
        <!-- AdminLTE App -->
        <script src="dist/js/app.min.js" type="text/javascript"></script>
        <!-- AdminLTE for demo purposes -->
        <!-- page script -->
        <!-- DATA PICKER SCRIPT -->
		<script src="plugins/moment-2.10.6/moment.js" type="text/javascript"></script>
		
        <script src="plugins/datepicker/bootstrap-datepicker.js" type="text/javascript"></script>
         <!-- jQuery Knob -->
        <script src="plugins/knob/jquery.knob.js" type="text/javascript"></script>
		<!--on/of-->
		<script src="js/jquery.weekLine.min.js" type="text/javascript"></script>
		
	


        <script type="text/javascript">
		

      
    
     $(document).ready(function() {
  
        $(function () {
        /* jQueryKnob */

        $(".knob").knob({
          /*change : function (value) {
           //console.log("change : " + value);
           },
           release : function (value) {
           console.log("release : " + value);
           },
           cancel : function () {
           console.log("cancel : " + this.value);
           },*/
          draw: function () {

			
            // "tron" case
            if (this.$.data('skin') == 'tron') {

              var a = this.angle(this.cv)  // Angle
                      , sa = this.startAngle          // Previous start angle
                      , sat = this.startAngle         // Start angle
                      , ea                            // Previous end angle
                      , eat = sat + a                 // End angle
                      , r = true;
					  

              this.g.lineWidth = this.lineWidth;

              this.o.cursor
                      && (sat = eat - 0.3)
                      && (eat = eat + 0.3);

              if (this.o.displayPrevious) {
                ea = this.startAngle + this.angle(this.value);
                this.o.cursor
                        && (sa = ea - 0.3)
                        && (ea = ea + 0.3);
                this.g.beginPath();
                this.g.strokeStyle = this.previousColor;
                this.g.arc(this.xy, this.xy, this.radius - this.lineWidth, sa, ea, false);
                this.g.stroke();
              }

              this.g.beginPath();
              this.g.strokeStyle = r ? this.o.fgColor : this.fgColor;
              this.g.arc(this.xy, this.xy, this.radius - this.lineWidth, sat, eat, false);
              this.g.stroke();

              this.g.lineWidth = 2;
              this.g.beginPath();
              this.g.strokeStyle = this.o.fgColor;
              this.g.arc(this.xy, this.xy, this.radius - this.lineWidth + 1 + this.lineWidth * 2 / 3, 0, 2 * Math.PI, false);
              this.g.stroke();

              return false;
            }
          }
        });  /* END JQUERY KNOB */
    });
    
    
    /*MAKE DIVS OPAQUE*/
    $(function divOpacity(){
        if(/*'#divElement1Row1' == draggable && '#divOperator1' == draggable &&*/ '#divElement3Row1' !== '0' ){
            $('#divRow2').change({opacity:1});
        }
    });
   });
   
   
   




        </script>


  </body>
</html>








<?php
		if(isset($_GET['resultString']))
		{
			$resultString=html(isset($_GET['resultString']) ? $_GET['resultString'] : '');
			$idAtt=html(isset($_GET['idAtt']) ? $_GET['idAtt'] : '');
			$commandId=html(isset($_GET['commandId']) ? $_GET['commandId'] : '');
			$commandName=html(isset($_GET['commandName']) ? $_GET['commandName'] : '');
			$validity=html(isset($_GET['validity']) ? $_GET['validity'] : '');
			$alarm=html(isset($_GET['alarm']) ? $_GET['alarm'] : '');
			$alarmString=html(isset($_GET['alarmString']) ? $_GET['alarmString'] : '');
			$alarmClearedString=html(isset($_GET['alarmClearedString']) ? $_GET['alarmClearedString'] : '');
			$hold=html(isset($_GET['holdField']) ? $_GET['holdField'] : '');
			$holdActuation=html(isset($_GET['holdActuationField']) ? $_GET['holdActuationField'] : '');
			$copy=html(isset($_GET['copy']) ? $_GET['copy'] : '');
			
			echo "<span id='param' style='display:none'>".$resultString."#".$idAtt."#".$commandName."#".$commandId."#".$validity."#".$alarm."#".$alarmString."#".$alarmClearedString."#".$hold."#".$holdActuation."#".$copy."</span>";
		}
		
		if(isset($_GET['videoNodeId']))
		{
			$kind=html(isset($_GET['kind']) ? $_GET['kind'] : '');
			$videoNodeId=html(isset($_GET['videoNodeId']) ? $_GET['videoNodeId'] : '');
			echo "<span id='param2' style='display:none'>".$kind."#".$videoNodeId."</span>";
			
		}
		
		
			
?>