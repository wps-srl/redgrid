<?php require_once __DIR__ . "/server/auth.php"; ?>
<!DOCTYPE html>
<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
	require_once __DIR__ . "/server/db_connection.php";
	//include("server/update_chart.php");
	//include("server/update_map.php");
	include("server/query_probe_details.php");
            
        /*$id = "";
        if (isset($_GET['id']))
            $id = $_GET['id'];
            
        $rowData = details($id);
        $name = $rowData['name'];
        $lat = $rowData['latitude'];
        $lon = $rowData['longitude'];
        $ip = $rowData['ip_address'];
        $freq = $rowData['optimal_frequency'];
        $nodeType = $rowData['kind'];*/
?>

<html>
  <head>
  
    <meta name="viewport" content="initial-scale=1.0, user-scalable=no" />
     <!-- REQUIRED JS SCRIPTS -->

    <!-- jQuery 2.1.4 -->
    <script src="plugins/jQuery/jQuery-2.1.4.min.js"></script>
    <!-- Bootstrap 3.3.2 JS -->
    <script src="bootstrap/js/bootstrap.min.js" type="text/javascript"></script>
     <!-- DATA TABES SCRIPT -->
    <script src="plugins/datatables/jquery.dataTables.min.js" type="text/javascript"></script>
    <script src="plugins/datatables/dataTables.bootstrap.min.js" type="text/javascript"></script>
    <!-- DATA PICKER SCRIPT -->
	<script src="plugins/moment-2.10.6/moment.js" type="text/javascript"></script>
    <script src="plugins/datepicker/bootstrap-datepicker.js" type="text/javascript"></script>
    <!-- AdminLTE App -->
    <script src="dist/js/app.min.js" type="text/javascript"></script>
    <script type="text/javascript" src="https://maps.googleapis.com/maps/api/js?key=<?php echo urlencode(redgrid_config("google_maps_key")); ?>"></script>
    <script src="js/Chart.js"></script>
    <!-- script to draw and resize charts-->
    <script src="plugins/flot/jquery.flot.min.js" type="text/javascript"></script>
    <!--<script src="plugins/flot/jquery.flot.resize.min.js" type="text/javascript"></script> -->
    <!-- page js functions script -->
    <script src="js/probeDetails.js?v=3" type="text/javascript"></script>
    
    
	<meta charset="UTF-8">
    <title>redGrid | Probe details</title>
    <meta content='width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no' name='viewport'>
    <!-- Bootstrap 3.3.4 -->
    <link href="bootstrap/css/bootstrap.min.css" rel="stylesheet" type="text/css" />
    <!-- Font Awesome Icons -->
    <link href="plugins/font-awesome-4.4.0/css/font-awesome.min.css" rel="stylesheet" type="text/css" />
    <!-- Ionicons -->
    <link href="plugins/ionicons/css/ionicons.min.css" rel="stylesheet" type="text/css"/>
        <!-- DATA TABLES -->
    <link href="plugins/datatables/dataTables.bootstrap.css" rel="stylesheet" type="text/css" />
    <!-- date picker -->
    <link href="plugins/datepicker/datepicker.css" rel="stylesheet" type="text/css">
    <!-- Theme style -->
    <link href="dist/css/AdminLTE.min.css" rel="stylesheet" type="text/css" />
    <!-- AdminLTE Skins. We have chosen the skin-blue for this starter
          page. However, you can choose any other skin. Make sure you
          apply the skin class to the body tag so the changes take effect.
    -->
    <link href="dist/css/skins/skin-red.min.css" rel="stylesheet" type="text/css" />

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
        <a href="#" class="logo">
          <!-- mini logo for sidebar mini 50x50 pixels -->
          <span class="logo-mini">r<b>G</b></span>
          <!-- logo for regular state and mobile devices -->
          <span class="logo-lg">red<b>Grid</b></span>
        </a>

		<!-- *************************************************
             Header Navbar 
			 top bar                               -->
			 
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
                  <!--<li class="user-body" style="display: none;">
                    <div class="col-xs-4 text-center">
                      <a href="#">Followers</a>
                    </div>
                    <div class="col-xs-4 text-center">
                      <a href="#">Sales</a>
                    </div>
                    <div class="col-xs-4 text-center">
                      <a href="#">Friends</a>
                    </div>
                  </li>-->
                  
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

  	  <!-- *************************************************
           Content Wrapper. Contains page content
           Barra side left                       -->
		   
      <div class="content-wrapper">
        <!-- Content Header (Page header) -->
        <section class="content-header">
		
          <h1>
           <!-- <strong>Network information</strong>-->
           <i class="fa fa-cog"></i> &nbsp Probe details
          </h1>
		  
          <ol class="breadcrumb">
            <li><a href="home"><i class="fa fa-dashboard"></i> Home</a></li>
            <li><a href="network_tree.php"> Network tree</a></li>
            <li class="active">Here</li>
          </ol> 
        </section>

		<section class="content">

          <!-- *************************************************
             insert the page content here -->
			 
			 	<!--<div class="container"> -->	
				<!--</div>	-->
								

                                <div class="row">
                                    <div class="col-sm-12">
                                    <div class="box box-info">
                                        <div class="box-header with-border bg-info">
                                            <i class="fa fa-search"></i><h3 class="box-title">&nbsp Search:</h3>
                                        </div>
                                        <div class="box-body">
                                            <div><h3 style="margin-top: 8px; float:left">Search by: &nbsp </h3>
                                            <!--<label for="VC"><input type="radio" id="VC" name="VisibleCheckbox" />&nbsp Day </label>&nbsp <label for="VC1"><input type="radio" id="VC1" name="VisibleCheckbox" />&nbsp Month </label>&nbsp <label for="VC2"><input type="radio" id="VC2" name="VisibleCheckbox" />&nbsp Year </label>-->
                                        
                                            <select id="searchBy" style="margin-top: 8px">
                                            <option selected="selected" value="day">Day</option>
                                            <option value="month">Month</option>
                                            <option value="year">Year</option>
                                          </select>
                                            
                                            <div class="input-group" style="width: 400px; float: right;">
                                        <div class="input-group-addon">
                                        <i class="fa fa-calendar"></i>
                                        
                                        </div>
                                            
                                    <input type="text" class="datepicker form-control pull-right" id="reservation"/>
                                    <span class="input-group-btn">
                                        <button style="margin-right: 20px" type="button" class="btn btn-default btn-flat" id="search"><span class="glyphicon glyphicon-search"></span></button>
                                        <button type="button" class="btn btn-success btn-flat" id="report"><span class="glyphicon glyphicon-download-alt"></span></button>
                                    </span>
                                     
                                        </div>
                                            </div>
                                            
                                        </div><!-- div closing the box header-->
                                    </div>
                                        
                                    </div>
                                </div>
                                
				<div class="row">
							
					<div class="col-md-6" >
					
								<div class="box box-danger">
					
									<div class="box-header with-border bg-danger">
                                                                            
										<i class="ion-stats-bars"></i> <h3 class="box-title" id="chartTitleText">Signals received today:</h3>
										
									</div>
                                                                    <div class="box-body" id="box-chart">
                                                                    <canvas id="myLineChart" width="480px" height="380px"></canvas>
                                                                    </div>
                                                                    
                                                                  </div>
										
					</div>
							
							
					<div class="col-md-6">
						
							<div class="box box-warning" style="height:454px">
							   
							   
									<div class="box-header with-border bg-warning">
									  <i class="ion-stats-bars"></i><h3 class="box-title">&nbsp Signals sent by the probe</h3>
									 
									</div>
								
								
								<div class="box-body" id="appendtable">
									<table id="tableNodes" class="table table-bordered table-hover">
                                                                            <thead>
                                                                              <tr>
                                                                                <th>ID</th>
                                                                                <th>Node ID</th>
                                                                                <th>Data sent</th>
                                                                                <th>Transmission date</th>
                                                                                
                                                                              </tr>
                                                                            </thead>
                                                                            <tbody id="nodes">

                                                                            </tbody>
                                                                        </table>
								</div>
							</div>
						
					</div>		
                </div>
								
								
				<div class="row">
						
						<div class="col-md-6" >

							<div class="box box-success">
								
                                <!-- put probe details here instead of commands-->
								<div class="box-header with-border bg-success">
									<i class="ion-information-circled"></i><h3 class="box-title">&nbsp Probe details</h3>
                                </div>
                                
								<div class="box-body">
									
									<form role="form">
											  
											  <div class="row">
											  
															<div class="col-md-4">
															  
																<div class="form-group">
																	<label for="nodeId">Node ID:</label>
																	<input type="text" class="form-control" id="nodeIdCompOverlay" disabled name="nodeId" value=""/>
																	<span id = "error_idNode"></span>
																</div> 
															  
															</div>
														
															<div class="col-md-4">
															  
																<div class="form-group">
															<label for="port_name">Port:</label>
															<input type="text" class="form-control" id="portCompOverlay" disabled name="port_name" value=""/>
															<span id = "error_port"></span>
													  </div>
															  
															</div>
															<div class="col-md-4">
															  
															   <div class="form-group">
															<label for="kind">Probe type:</label>
															<input type="text" class="form-control" id="kindCompOverlay" disabled name="kind" value=""/>
															<span id = "error_kind"></span>
													  </div>  
															  
															</div>
												</div>
												 <div class="row">
															<div class="col-md-4">
															  
															  <div class="form-group">
															<label for="name">Name:</label>
															<input type="text" class="form-control" id="nameCompOverlay" disabled name="name" value=""/>
															<span id = "error_name"></span>
													  </div> 
															  
															</div>
															<div class="col-md-4">
															  
															   <div class="form-group">
															<label for="parameters">parameters:</label>
															<input type="text" class="form-control" id="parametersCompOverlay" disabled name="parameters" value=""/>
															<span id = "error_parameters"></span>
													  </div> 
															  
															</div>
															
													
											  </div>
	
									</form>
                                                                
								</div>
							</div>
							
						</div>
						
						<div class="col-md-6" id="colDirectCommand" style="display:none;">

							<div class="box box-info">
								
                                <!-- put probe details here instead of commands -->
								<div class="box-header with-border bg-info">
									<i class="ion-information-circled"></i><h3 class="box-title">&nbsp Direct command</h3>
                                </div>
                                
								<div class="box-body">
									
									<form role="form">
									
										<div class="row">
											  
											<div class="col-md-6">
											  
												<div class="form-group">
													<label for="nodeId">Operator:</label>
													<!--<input type="text" class="form-control" id="directOperators" value=""/>-->
													<br>
													<select id="slcDirect" style="width:200px; height:35px; text-align:center;" >
													
														  <option value="on">On</option>
														  <option value="of">Of</option>
														 
													</select>
											  
												</div>
											</div>
											
											<div class="col-md-6">
											  
												<div class="form-group">
													<label for="nodeId">Value:</label>
													<input type="text" class="form-control" id="directValue" value="" disabled />
													
												</div> 
											  
											</div>
											
										</div>
										<div class="row">
										
											<div class="col-md-12">
												<center><button type="button" id="directCommand" class="btn-lg btn-info" style="margin-top:24px;">Run command</i></button></center>
											</div>
											
										</div>
									
									</form>
									
								</div>
							</div>
						</div>
                  
				</div>	
                                
        </section><!-- /.content -->
      </div><!-- /.content-wrapper -->
      
	  
   	  <!-- *************************************************
           Main Footer -->
      <footer class="main-footer">
        <!-- To the right -->
        <div class="pull-right hidden-xs">

        </div>
        <!-- Default to the left -->
        <strong>Copyright &copy; 2010-2026 <?php include("footer.php") ?>.</strong> Licensed under the <a href="https://eupl.eu/1.2/en/">EUPL-1.2</a>.
      </footer>
      
	  <!-- *************************************************
           Control Sidebar
           right menu control              		 -->     
		   
      <aside class="control-sidebar control-sidebar-dark">                
        <!-- Create the tabs -->
        <ul class="nav nav-tabs nav-justified control-sidebar-tabs">
          <li class="active"><a href="#control-sidebar-home-tab" data-toggle="tab"><i class="fa fa-home"></i></a></li>
          <li><a href="#control-sidebar-settings-tab" data-toggle="tab"><i class="fa fa-gears"></i></a></li>
        </ul>
        <!-- Tab panes -->
        <div class="tab-content">
          <!-- Home tab content -->
          <div class="tab-pane active" id="control-sidebar-home-tab">
            <h3 class="control-sidebar-heading">Recent Activity</h3>
            <ul class='control-sidebar-menu'>
              <li>
                <a href='javascript::;'>
                  <i class="menu-icon fa fa-birthday-cake bg-red"></i>
                  <div class="menu-info">
                    <h4 class="control-sidebar-subheading">Langdon's Birthday</h4>
                    <p>Will be 23 on April 24th</p>
                  </div>
                </a>
              </li>              
            </ul><!-- /.control-sidebar-menu -->

            <h3 class="control-sidebar-heading">Tasks Progress</h3> 
            <ul class='control-sidebar-menu'>
              <li>
                <a href='javascript::;'>               
                  <h4 class="control-sidebar-subheading">
                    Custom Template Design
                    <span class="label label-danger pull-right">70%</span>
                  </h4>
                  <div class="progress progress-xxs">
                    <div class="progress-bar progress-bar-danger" style="width: 70%"></div>
                  </div>                                    
                </a>
              </li>                         
            </ul><!-- /.control-sidebar-menu -->         

          </div><!-- /.tab-pane -->
          <!-- Stats tab content -->
          <div class="tab-pane" id="control-sidebar-stats-tab">Stats Tab Content</div><!-- /.tab-pane -->
          <!-- Settings tab content -->
          <div class="tab-pane" id="control-sidebar-settings-tab">            
            <form method="post">
              <h3 class="control-sidebar-heading">General Settings</h3>
              <div class="form-group">
                <label class="control-sidebar-subheading">
                  Report panel usage
                  <input type="checkbox" class="pull-right" checked />
                </label>
                <p>
                  Some information about this general settings option
                </p>
              </div><!-- /.form-group -->
            </form>
          </div><!-- /.tab-pane -->
        </div>
      </aside><!-- /.control-sidebar -->
	  
	  
	  
      <!-- Add the sidebar's background. This div must be placed
           immediately after the control sidebar -->
      <div class='control-sidebar-bg'></div>
    </div><!-- ./wrapper -->
	
	

    <!-- Optionally, you can add Slimscroll and FastClick plugins.
          Both of these plugins are recommended to enhance the
          user experience. Slimscroll is required when using the
          fixed layout. -->
  </body>
</html>