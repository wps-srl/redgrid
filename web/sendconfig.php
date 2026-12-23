<?php require_once __DIR__ . "/server/auth.php"; require_administrator(); ?>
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
                    <h1 class="box-title"><i class="fa fa-phone"></i>
				CONFIGURE SENDING
                    </h1>
                  
                </section>

	    <section class="content">

                  
                           <div class="row">


				<?php 
						$ini = parse_ini_file("store/smsConfig.ini");
						$username=$ini["USERNAME"];
						$pass=$ini["PASSWORD"];

						$ini2 = parse_ini_file("store/mailConfig.ini");
						$mailUsername=$ini2["USERNAME"];
						$mailPass=$ini2["PASSWORD"];
						$mailHost=$ini2["HOST"];

						echo    "<div class='col-md-4' >
				                         	<div class='box box-info' style='height:315px'>
                            				    <div class='box-header with-border'>
				                                    <i class='fa fa-phone'></i>
				                                    <h3 id='hTitle' class='box-title'>PARAMETERS SMS</h3> 
                            				        <h3 id='hmess' class='box-title'></h3>
									<div style='float:right' ><button class='btn btn-default btn-sm' onclick='saveParams()'><span class='fa fa-floppy-o'></span></button></div>
				                                </div>	
                           			    		<div class='box-body'>
									<div class='form-group'>
                                               				<label>Service</label>
                                               				<select class='form-control' id='serviceSms' name='idm'>
											<option value='skebby'>Skebby</option>
										</select>
                                            			</div>

                                   				 <div class='form-group'>
                                               				<label>Username</label>
                                               				<input type='text' class='form-control' id='username' name='idm'  value='$username'>
                                            			</div>
									<div class='form-group'>
                                               				<label>Password</label>
                                               				<input type='password' class='form-control' id='password' name='idm'  value='$username'>
                                            			</div>
									

                                			   	</div>

                           				  </div>
							</div>";
						
							echo "<div class='col-md-4' >
				                         	<div class='box box-info' style='height:315px'>
                            				    <div class='box-header with-border'>
				                                    <i class='fa fa-envelope'></i>
				                                    <h3 id='hTitle' class='box-title'>PARAMETERS MAIL</h3> 
                            				        <h3 id='hmess' class='box-title'></h3>
									<div style='float:right' ><button class='btn btn-default btn-sm' onclick='saveParamsMail()'><span class='fa fa-floppy-o'></span></button></div>
				                                </div>	
                           			    		<div class='box-body'>
									<div class='form-group'>
                                               				<label>Host</label>
                                               				<input type='text' class='form-control' id='hostMail' name='idm'  value='$mailHost'>
                                            			</div>

                                   				 <div class='form-group'>
                                               				<label>Username</label>
                                               				<input type='text' class='form-control' id='usernameMail' name='idm'  value='$mailUsername'>
                                            			</div>
									<div class='form-group'>
                                               				<label>Password</label>
                                               				<input type='password' class='form-control' id='passwordMail' name='idm'  value='$mailPass'>
                                            			</div>
									

                                			   	</div>

                           				  </div>
							</div>";

			
						

				//	}
					


				?>

                         
                        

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
		  
<script>
		function saveParams(){
	
			var username=$("#username").val();
			var password=$("#password").val();
			var service=$("#serviceSms").val();
	
			
			$.ajax({
	 
	 			 url: "server/configSms.php", method: "POST", data: {u: username, p: password, s: service},
				  success: function(data){
			
					if(data=='ok')
						alert("Parameters successfully saved");
					else{
						alert(data);	

					}
	
				}
	 	
			});        

	
		}


		  function saveParamsMail(){
	
			var usernameMail=$("#usernameMail").val();
			var passwordMail=$("#passwordMail").val();
			var hostMail=$("#hostMail").val();
	
			
			$.ajax({
	 
	 			 url: "server/configMail.php", method: "POST", data: {u: usernameMail, p: passwordMail, h: hostMail},
				  success: function(data){
			
					if(data=='ok')
						alert("Parameters successfully saved");
					else{
						alert(data);	

					}
	
				}
	 	
			});        

	
		}
		
	</script>


  </body>
</html>