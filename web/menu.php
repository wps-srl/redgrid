<?php if (!function_exists("is_administrator")) exit; ?>

<ul class="sidebar-menu">
            
            <!-- Optionally, you can add icons to the links -->
			<li><a href="home.php"><i class='fa fa-home'></i> <span>Home</span></a></li>
            <li><a href="network_tree.php"><i class='fa fa-sitemap'></i> <span>Network tree</span></a></li>
			<li><a href="events.php"><i class='fa fa-exclamation-triangle'></i> <span>Events</span></a></li>
			<li><a href="report.php"><i class='fa  fa-bar-chart-o'></i> <span>Report</span></a></li>
			<li  style="pointer-events: none; cursor: default;"><a href="rules.php"><i class='fa  fa-gears'></i> <span>Rules</span></a></li>
<?php if (is_administrator()) { ?>	<li><a href="sendconfig.php"><i class="fa fa-phone"></i>  <span>Sending parameters</span></a></li><?php } ?>
					
            
          </ul>
