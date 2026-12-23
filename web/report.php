<?php require_once __DIR__ . "/server/auth.php"; ?>
<!DOCTYPE html>




<html>
  <head>
     <meta name="viewport" content="initial-scale=1.0, user-scalable=no" />
    
    <script src="js/Chart.js"></script>
	<script src="plugins/jQuery/jQuery-2.1.4.min.js"></script>
	<!--<script src="js/jquery-1.11.3.min.js"></script>-->
	

	
	<!--calendar-->
	<script src="plugins/moment-2.10.6/moment.js" type="text/javascript"></script>
    <script src="plugins/datepicker/bootstrap-datepicker.js" type="text/javascript"></script>
	
	<meta charset="UTF-8">
    <title>redGrid | Report</title>
    <meta content='width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no' name='viewport'>
    <!-- Bootstrap 3.3.4 -->
    <link href="bootstrap/css/bootstrap.min.css" rel="stylesheet" type="text/css" />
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
	<!-- date picker// for the calendar -->
    <link href="plugins/datepicker/datepicker.css" rel="stylesheet" type="text/css">
	<!-- table-->
	<link href="plugins/datatables/dataTables.bootstrap.css" rel="stylesheet" type="text/css" />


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
                  <span class="hidden-xs"><?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */ echo html($_SESSION['nickname']); ?></span>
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
          <h1 class='fa  fa-bar-chart-o'> <b> &nbsp Report</b></h1>
		  <ol class="breadcrumb">
              <li><a href="home.php"><i class="fa fa-dashboard"></i> Home </a></li>
			  <li class="active">Here</li>
          </ol>

        </section>
        
        
        <!-- Main content -->
        <section class="content">
     
			<div class="row">
                    <div class="col-md-12">
                                                
                        <!--DOWNLOAD-->
                        <div class="row">
                        <div class="col-md-12" style="padding-left: 30px; padding-right: 30px;">
                            <div class="panel panel-default" style="padding: 10px;text-align:right">
                                <div class="row">
                                    <div class="col-md-4">
                                        <div class="input-group input-group-sm">
                                            <span class="form-group input-group-btn">
                                                <button class="btn btn-danger" id="report" type="button"><i class="fa fa-download"></i> DOWNLOAD</button>
                                            </span>
                                            <input type="text" class="form-control" id="fileName" width="20px" placeholder="File name...">
                                        </div>
                                    </div>
                                    <div class="col-md-8"></div>
                                </div>
                            </div>
                        </div>    
                    </div>
                        
                    <!--Box1-->
                    <div class="col-md-4 col-sm-12 col-xs-12">
                        <div class="panel panel-default" style="height: 300px;">
                            <div class="panel-heading">
                                <center>
                                    <i class="fa fa-archive" style="color: #dd4b39;"></i>
                                    <strong> Report</strong>
                                </center>
                            </div>
                            <div class="panel-body">
                                <div class="form-group">                                                             
                                        <div class="radio">
                                            <label>
                                                <input type="radio" name="optionsRadios" id="optionsRadios3" checked="" value="history">
                                                HISTORY
                                            </label>
                                        </div>
                                    </div>  

                                <hr style="margin-bottom: 43px; margin-top: 38px;">

                                <select class="form-control" id="slctReportFormat">
                                    <option value="csv">csv</option>
                                    <option value="txt">txt</option>
                                </select> 
                            </div>
                        </div>
                    </div>
                        
                    <!--Box2-->
                    <div class="col-md-4 col-sm-12 col-xs-12">
                        <div class="panel panel-default" style="height: 300px;">
                            <div class="panel-heading">
                                <center>
                                    <i class="fa fa-calendar" style="color: #dd4b39;"></i>
                                    <strong> Period</strong>
                                </center>
                            </div>
                            <div class="panel-body">
                                <div class="form-group">
                                    <label for="slctSearch" class="col-sm-12 control-label">PERIOD</label>
                                    <div class="col-sm-12" style="margin-bottom:10px">
                                        <select class="form-control" id="slctSearch" >
                                            <option value="d">Day</option>
                                            <!--<option value="m">Month</option>
                                            <option value="a">Year</option>-->
                                            <option value="i">Range</option>
                                        </select>
                                    </div>

                                    <label for="reservation" class="col-sm-12 control-label">FROM</label>
                                    <div class="col-sm-12" style="margin-bottom:10px">
                                        <input class="form-control" type="text" id="from">
                                    </div>

                                    <label for="reservation2" class="col-sm-12 control-label">TO</label>
                                    <div class="col-sm-12" style="margin-bottom:10px">
                                        <input class="form-control" type="text" disabled="" id="to">
                                    </div>
                                </div>
                            </div>
                        </div>
                    </div>
                        
                    <!--Box3-->
                    <div class="col-md-4 col-sm-12 col-xs-12">
                        <div class="panel panel-default" style="height: 300px;">
                            <div class="panel-heading">
                                <center>
                                    <i class="fa fa-table" style="color: #dd4b39;"></i>
                                    <strong> Readings</strong>
                                </center>
                            </div>
                            <div class="panel-body">
                                <div class="form-group">
                                    <label for="slctData" class="col-sm-12 control-label">DATA</label>
                                    <div class="col-sm-12" style="margin-bottom:10px">
                                        <select class="form-control" id="slctData" >
                                            <option value="all">All data</option>
                                            <option value="group">Single Node</option>
                                        </select>
                                    </div>
                                    <label for="slctGroup" class="col-sm-12 control-label">NODE</label>
                                    <div class="col-sm-12" style="margin-bottom:10px">
                                        <select class="form-control" id="slctGroup"  disabled="">
                                            <option value="none"></option>
                                            <?php
							global $conn;	
							require_once __DIR__ . "/server/db_connection.php";							
							$queryn = "SELECT * FROM nodes";
							$result = mysqli_query($conn,$queryn);
							while($rowData=fetch_html($result))
								echo "<option value='".$rowData[0]."'>".$rowData[1]."</option>";
						  ?>
                                        </select>
                                    </div>
                                    <label for="slctReading" class="col-sm-12 control-label">READING</label>
                                    <div class="col-sm-12" style="margin-bottom:10px">
                                        <select disabled="" class="form-control" id="slctReading" >
                                            <option value="none"></option>
                                        </select>
                                    </div>
                                </div>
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
   
   
     
 
 
  <script>
<?php
	// readings of each node, for the menu of the page
	$readings = array();
	$result = mysqli_query($conn, "SELECT node_code, port_name, name FROM probe ORDER BY name");
	while ($row = mysqli_fetch_assoc($result))
		$readings[$row["node_code"]][$row["port_name"]] = $row["name"];
	echo "var reportReadings = " . json_encode($readings, JSON_HEX_TAG | JSON_FORCE_OBJECT) . ";\n";
?>
  </script>
  <script src="js/report.js?v=3" type="text/javascript"></script>	
    <!-- Bootstrap 3.3.2 JS -->
    <script src="bootstrap/js/bootstrap.min.js" type="text/javascript"></script>
    <!-- AdminLTE App -->
    <script src="dist/js/app.min.js" type="text/javascript"></script>
	<!-- DATA TABES SCRIPT -->
    <script src="plugins/datatables/jquery.dataTables.min.js" type="text/javascript"></script>
    <script src="plugins/datatables/dataTables.bootstrap.min.js" type="text/javascript"></script>
	<!-- SlimScroll -->
    <script src="plugins/slimScroll/jquery.slimscroll.min.js" type="text/javascript"></script>
    <!-- FastClick -->
    <script src='plugins/fastclick/fastclick.min.js'></script>
        <script src="plugins/daterangepicker/daterangepicker.js" type="text/javascript"></script>
        <!-- datepicker -->
        <script src="plugins/datepicker/bootstrap-datepicker.js" type="text/javascript"></script>
	<script src="plugins/datepicker/locales/bootstrap-datepicker.it.js" type="text/javascript"></script>
    <!-- AdminLTE for demo purposes -->
  



  </body>
</html>