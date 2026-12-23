<?php require_once __DIR__ . "/server/auth.php"; ?>
<!DOCTYPE html>


<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
?>


<html>
  <head>
    <meta name="viewport" content="initial-scale=1.0, user-scalable=no" />
    <script src="js/Chart.js"></script>
	<script src="plugins/jQuery/jQuery-2.1.4.min.js"></script>
	<script src="js/script.js"></script>
	
	<meta charset="UTF-8">
    <title>redGrid | Profile</title>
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
                  
					  
				  <li class="user-footer">
                    <div class="pull-left">
                      <a href="profile.php" style="pointer-events: none; cursor: default;" class="btn btn-default btn-flat">Profile</a>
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
         <!-- <h1>
            profile
            </br>
            <small></small>
          </h1>-->
		  <ol class="breadcrumb">
              <li><a href="home.php"><i class="fa fa-dashboard"></i> Home </a></li>
			  <li class="active">Here</li>
          </ol>

        </section>
		<section>
				
			
			<div class="row">
			<div class="col-sm-6 col-sm-offset-3" style="margin-top:10%">
			 <div class="register-box-body">
				<div class="register-logo">
					<a href="#"><b>Profile</b></a>
				</div>
				
				<!-- profile form-->
				<form name="profile" action="server/update_profile.php" method="post" onsubmit="return CheckMail();">
				  
				  <div class="form-group has-feedback">
					<label>Username</label>
				  	<input type="text" class="form-control" name="nickname" value="<?php echo html($_SESSION['nickname']);?>" disabled />
					<span class="glyphicon glyphicon-user form-control-feedback"></span>
				  </div>
				 
				  <div class="form-group has-feedback">
					<label>New password</label>
					<input type="password" class="form-control" name="password" placeholder="Leave it empty to keep the current one" autocomplete="new-password" />
					<span class="glyphicon glyphicon-lock form-control-feedback"></span>
				  </div>
				  
				  <div class="form-group has-feedback">
					<label>Email</label>
					<input type="email" class="form-control" name="Email" value="<?php echo html($_SESSION['email']);?>" />
					<span class="glyphicon glyphicon-envelope form-control-feedback"></span>
				  </div>
				  
				  <div class="form-group has-feedback">
					<label>Current password</label>
					<input type="password" class="form-control" name="currentPassword" required autocomplete="current-password" />
					<span class="glyphicon glyphicon-lock form-control-feedback"></span>
				  </div>

				  <div class="row">
				   
					<div class="col-xs-4 col-xs-offset-4">
					  <button type="submit" value='Register' class="btn btn-primary btn-block btn-flat">edit data</button>
					</div><!-- /.col -->
				  </div>
				</form>
				
			 </div>
			 </div>
	         <div>
		</section>
      
                    
      </div><!-- /.content-wrapper -->
             

			 
 
     <!-- Main Footer -->
     <footer class="main-footer">
        <!-- To the right -->
        <div class="pull-right hidden-xs">
         
        </div>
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