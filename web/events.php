<?php require_once __DIR__ . "/server/auth.php"; ?>
<!DOCTYPE html>

<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
	require_once __DIR__ . "/server/db_connection.php";
	include("server/query_events.php");
?>



<html>
  <head>
      <meta name="viewport" content="initial-scale=1.0, user-scalable=no" />

    <script src="js/Chart.js"></script>
	<script src="plugins/jQuery/jQuery-2.1.4.min.js"></script>
	<script src="js/events.js"></script>
	
	<!--calendar-->
	<script src="plugins/moment-2.10.6/moment.js" type="text/javascript"></script>
    <script src="plugins/datepicker/bootstrap-datepicker.js" type="text/javascript"></script>
	<link href="plugins/datatables/dataTables.bootstrap.css" rel="stylesheet" type="text/css" />
	  <link href="dist/css/skins/skin-red.min.css" rel="stylesheet" type="text/css" />
	<!-- date picker// for the calendar -->
    <link href="plugins/datepicker/datepicker.css" rel="stylesheet" type="text/css">

	
	<meta charset="UTF-8">
    <title>redGrid | Events</title>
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
       <!-- Content Header (Page header) -->
	    <section class="content-header">
        
			  <h1 class='fa fa-exclamation-triangle'><b>&nbsp Events </b> </h1>
			  
			  <ol class="breadcrumb">
				  <li><a href="home.php"><i class="fa fa-dashboard"></i> Home </a></li>
				  <li class="active">Here</li>
			  </ol>

        </section>
     	<section class="content">  
				<div class="row">
						<div class="col-sm-12">
							<div class="box box-info">
							
								<div class="box-header with-border">
									<div class="row">
										<div class="col-sm-2">
												<h3 class="box-title"><b>Search by:</b></h3>
										</div>		
										<div class="col-sm-2">
												<select id="slctSearch">
														<option value="1">Day</option>
														<option value="2">Month</option>
														<option value="3">Year</option>
														<option value="4">Range</option>
														<?php 
														// shows the event details when an event is clicked in home.php
														if(isset($_GET['data']))
															echo '<option value="5">All</option>';
														else
															echo '<option value="5" selected>All</option>';
														?>
												</select>
										</div>		
													<?php 
														
														// shows the event details when an event is clicked in home.php
														if(isset($_GET['data']))
														{
															$temp= $_GET['data'];
															$id= (int) $_GET['id'];
															
															$temp= explode(" ",$temp);
															$dat=explode("-",$temp[0]);
															//echo $dat[2];
															$data=count($dat)==3 ? html($dat[2]."/".$dat[1]."/".$dat[0]) : date('d/m/Y');
															//echo $data;
														
														}
													?>
										<div class="col-sm-3">
													<span>from:</span><Input  type = "text"  id="reservation" value="<?php if(!isset($_GET['data'])) echo date('d/m/Y', time()); else echo $data;  ?>" style="height: 40px; margin-left:1%;">
										</div>		
										
										<div class="col-sm-3">	  
													<span>to:</span><Input  type = "text"  id="reservation2" value="<?php echo date('d/m/Y', time());?>" style="height: 40px;  margin-left:2%;">
										</div>	
										
										<div class="col-sm-2">										
													<button style="float:right" type="button" class="btn btn-default btn-flat" id="search"><span class="glyphicon glyphicon-search"></span></button>
										</div>	
										
													<?php
												
														// changes the changeDetails function when an event is clicked in home.php
														if(isset($_GET['data']))
														{
																							?>
														<script>

																changeDetails(<?php echo $id; ?>);

														</script>
													
													<?php }
													?>
									
							   </div>
							</div>	
							</div>		
						</div>

				</div>
				<div class="row">
					<div class="col-md-6">
							<div class="box box-warning direct-chat direct-chat-warning">
							   
							
							  
									<div class="box-header with-border  bg-warning">
									 <i class="ion-alert-circled"></i>
									  <h3 class="box-title">&nbsp Events</h3>
									</div>
								
								<div class="direct-chat-messages"style="height:400px;">
									<div class="box-body" id="divEvents">
		
										<!--events content generated by php and javascript-->
									  
									</div><!-- /.box-body -->
								</div>

							</div>
					</div>
						
					<div class="col-md-6" >
							<div class="box box-success direct-chat direct-chat-success">

								<div class="box-header with-border bg-success">
									<i class="ion-alert-circled"></i>
									<h3 class="box-title">&nbsp Event details</h3>
								</div>
								
								<div class="direct-chat-messages"style="height:400px;">
									<div class="box-body" id="divForm">
										
										<form role="form">
											
											<div class="form-group">
											  <label>Event type</label>
											  <input id="kindInput" type="text" class="form-control" value="no event selected" disabled />
											</div>
											
											
											<div class="form-group">
											  <label>Description</label>
											  <textarea id="descriptionInput" class="form-control" rows="4" disabled> no event selected </textarea>
											</div>
											
											<div class="form-group">
											  <label>Date</label>
											  <input id="inputData" type="text" class="form-control" value="no event selected" disabled />
											</div>
										</form>
									</div><!-- /.box-body -->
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
     
        
    <!-- REQUIRED JS SCRIPTS -->

    <!-- jQuery 2.1.4 -->
    <!--<script src="plugins/jQuery/jQuery-2.1.4.min.js"></script>-->
    <!-- Bootstrap 3.3.2 JS -->
    <script src="bootstrap/js/bootstrap.min.js" type="text/javascript"></script>
    <!-- AdminLTE App -->
    <script src="dist/js/app.min.js" type="text/javascript"></script>

    <!-- Optionally, you can add Slimscroll and FastClick plugins.
          Both of these plugins are recommended to enhance the
          user experience. Slimscroll is required when using the
          fixed layout. -->
		  


  </body>
</html>