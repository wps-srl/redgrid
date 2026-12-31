-- SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
-- SPDX-License-Identifier: EUPL-1.2

-- MySQL dump 10.13  Distrib 5.6.45, for Linux (x86_64)
--
-- ------------------------------------------------------
-- Server version	5.6.45

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Table structure for table `rules`
--

DROP TABLE IF EXISTS `rules`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `rules` (
  `id` int(11) NOT NULL AUTO_INCREMENT,
  `name` varchar(500) NOT NULL,
  `nodeId` varchar(20) NOT NULL,
  `type` varchar(500) NOT NULL,
  `string` varchar(500) NOT NULL,
  `userString` varchar(500) NOT NULL,
  `alarm` varchar(500) NOT NULL,
  `alarmCleared` varchar(500) NOT NULL,
  `sec` int(11) NOT NULL,
  `out_sec` int(11) NOT NULL,
  `id_dest` varchar(500) NOT NULL,
  `module` varchar(100) DEFAULT NULL,
  `ref_node` varchar(20) DEFAULT NULL,
  `actionString` varchar(500) DEFAULT NULL,
  `conditionString` varchar(500) DEFAULT NULL,
  `dateVal` varchar(15) DEFAULT NULL,
  `timeVal` varchar(15) DEFAULT NULL,
  `dayVal` varchar(15) DEFAULT NULL,
  `sync` varchar(5) DEFAULT 'no',
  `ref_ports` varchar(500) DEFAULT NULL COMMENT 'Ports of ref_node used by the rule, separated by commas',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `rules`
--

/*!40000 ALTER TABLE `rules` DISABLE KEYS */;
/*!40000 ALTER TABLE `rules` ENABLE KEYS */;

--
-- Table structure for table `actions`
--

DROP TABLE IF EXISTS `actions`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `actions` (
  `id` int(11) NOT NULL AUTO_INCREMENT,
  `name` varchar(500) DEFAULT NULL,
  `nodeId` varchar(20) DEFAULT NULL,
  `type` varchar(500) NOT NULL,
  `string` varchar(500) DEFAULT NULL,
  `alarm` varchar(500) DEFAULT NULL,
  `alarmCleared` varchar(500) DEFAULT NULL,
  `sec` int(11) NOT NULL,
  `out_sec` int(11) NOT NULL,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `actions`
--

/*!40000 ALTER TABLE `actions` DISABLE KEYS */;
/*!40000 ALTER TABLE `actions` ENABLE KEYS */;

--
-- Table structure for table `events`
--

DROP TABLE IF EXISTS `events`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `events` (
  `event_id` int(11) NOT NULL AUTO_INCREMENT,
  `event_type` varchar(500) NOT NULL,
  `content` varchar(500) NOT NULL,
  `inserted_at` datetime NOT NULL,
  `id_rule` int(11) DEFAULT NULL,
  `state` varchar(4) DEFAULT NULL,
  `sent` varchar(5) DEFAULT 'no',
  PRIMARY KEY (`event_id`),
  KEY `event_date` (`inserted_at`),
  KEY `event_rule` (`id_rule`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `events`
--

/*!40000 ALTER TABLE `events` DISABLE KEYS */;
/*!40000 ALTER TABLE `events` ENABLE KEYS */;

--
-- Table structure for table `event_users`
--

DROP TABLE IF EXISTS `event_users`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `event_users` (
  `ideventsUsers` int(11) NOT NULL AUTO_INCREMENT,
  `name` varchar(90) DEFAULT NULL,
  `email` varchar(90) DEFAULT NULL,
  `telNumber` varchar(17) DEFAULT NULL,
  `sAvailability` time DEFAULT NULL,
  `eAvailability` time DEFAULT NULL,
  `dayWeek` varchar(27) DEFAULT NULL,
  `status` varchar(45) DEFAULT 'active',
  `info` varchar(45) DEFAULT NULL,
  `alarms` varchar(45) DEFAULT NULL,
  `maintenances` varchar(45) DEFAULT NULL,
  `module` varchar(20) DEFAULT 'redgrid',
  PRIMARY KEY (`ideventsUsers`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `event_users`
--

/*!40000 ALTER TABLE `event_users` DISABLE KEYS */;
/*!40000 ALTER TABLE `event_users` ENABLE KEYS */;

--
-- Table structure for table `functions`
--

DROP TABLE IF EXISTS `functions`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `functions` (
  `id_function` int(11) NOT NULL AUTO_INCREMENT,
  `label` varchar(500) NOT NULL,
  `val` varchar(500) NOT NULL,
  `kind` varchar(500) NOT NULL,
  PRIMARY KEY (`id_function`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `functions`
--

/*!40000 ALTER TABLE `functions` DISABLE KEYS */;
/*!40000 ALTER TABLE `functions` ENABLE KEYS */;

--
-- Table structure for table `nodes`
--

DROP TABLE IF EXISTS `nodes`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `nodes` (
  `node_id` varchar(20) NOT NULL,
  `name` varchar(500) NOT NULL,
  `is_new` tinyint(1) NOT NULL,
  `latitude` double DEFAULT NULL,
  `longitude` double DEFAULT NULL,
  `ip_address` varchar(15) DEFAULT NULL,
  `optimal_frequency` int(11) DEFAULT NULL,
  `kind` varchar(500) NOT NULL,
  `id_rule` int(11) DEFAULT NULL,
  `status` varchar(8) DEFAULT NULL,
  `vpn_name` varchar(64) DEFAULT NULL,
  PRIMARY KEY (`node_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

-- the server itself is the root of the network tree
INSERT INTO `nodes` (`node_id`,`name`,`is_new`,`latitude`,`longitude`,`optimal_frequency`,`kind`) VALUES ('000000000000','Server',0,0,0,0,'server');

--
-- Dumping data for table `nodes`
--

--
-- Table structure for table `node_tree`
--

DROP TABLE IF EXISTS `node_tree`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `node_tree` (
  `parent_code` varchar(20) NOT NULL DEFAULT '',
  `child_code` varchar(20) NOT NULL DEFAULT '',
  PRIMARY KEY (`parent_code`,`child_code`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `node_tree`
--

--
-- Table structure for table `video_ports`
--

DROP TABLE IF EXISTS `video_ports`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `video_ports` (
  `port_name` int(11) NOT NULL AUTO_INCREMENT,
  `node` varchar(20) NOT NULL,
  `server` varchar(500) NOT NULL,
  `userName` varchar(500) NOT NULL,
  `password` varchar(500) NOT NULL,
  PRIMARY KEY (`port_name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `video_ports`
--

/*!40000 ALTER TABLE `video_ports` DISABLE KEYS */;
/*!40000 ALTER TABLE `video_ports` ENABLE KEYS */;

--
-- Table structure for table `signals`
--

DROP TABLE IF EXISTS `signals`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `signals` (
  `signal_id` int(11) unsigned NOT NULL AUTO_INCREMENT,
  `node_code` varchar(20) NOT NULL,
  `measurement` double NOT NULL,
  `inserted_at` datetime NOT NULL,
  `port` varchar(12) DEFAULT NULL,
  PRIMARY KEY (`signal_id`),
  KEY `reading_date` (`node_code`,`port`,`inserted_at`),
  KEY `reading_value` (`node_code`,`port`,`measurement`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `signals`
--


--
-- Table structure for table `probe`
--

DROP TABLE IF EXISTS `probe`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `probe` (
  `probe_id` int(20) NOT NULL AUTO_INCREMENT,
  `node_code` varchar(20) NOT NULL,
  `port_name` varchar(12) NOT NULL,
  `kind` varchar(500) NOT NULL,
  `name` varchar(500) NOT NULL,
  `parameters` varchar(500) NOT NULL,
  `reading` varchar(20) DEFAULT NULL,
  `unit` varchar(64) DEFAULT NULL,
  PRIMARY KEY (`probe_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `probe`
--


--
-- Table structure for table `system_status`
--

DROP TABLE IF EXISTS `system_status`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `system_status` (
  `state_id` int(11) NOT NULL AUTO_INCREMENT,
  `kind` varchar(500) NOT NULL,
  `content` varchar(500) NOT NULL,
  `inserted_at` datetime NOT NULL,
  PRIMARY KEY (`state_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `system_status`
--

/*!40000 ALTER TABLE `system_status` DISABLE KEYS */;
/*!40000 ALTER TABLE `system_status` ENABLE KEYS */;

--
-- Table structure for table `users`
--

DROP TABLE IF EXISTS `users`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `users` (
  `user_id` int(11) unsigned NOT NULL AUTO_INCREMENT,
  `name` varchar(500) NOT NULL,
  `password` varchar(500) NOT NULL,
  `kind` varchar(500) NOT NULL,
  `email` varchar(500) NOT NULL,
  `key_control` varchar(32) NOT NULL,
  `verified` int(1) NOT NULL,
  PRIMARY KEY (`user_id`)
) ENGINE=InnoDB  DEFAULT CHARSET=utf8mb4;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `users`
--

/*!40000 ALTER TABLE `users` DISABLE KEYS */;
/*!40000 ALTER TABLE `users` ENABLE KEYS */;
DROP TABLE IF EXISTS `event_user_rules`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `event_user_rules` (
  `id` int(11) NOT NULL AUTO_INCREMENT,
  `ideventsUsers` int(11) DEFAULT NULL,
  `idRule` int(11) DEFAULT NULL,
  `sentToEmail` int(5) DEFAULT '1',
  `sentToSms` int(5) DEFAULT '1',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB  DEFAULT CHARSET=utf8mb4;

INSERT INTO `functions` VALUES (1,'=','eq','conditionActuation'),(2,'&#60','lt','condition'),(3,'&#62','gt','condition'),(4,'&#8805','gq','condition'),(5,'&#8804','lq','condition'),(6,'&#8800','ne','condition'),(7,'pwm','pwm','actuation'),(8,'dot','dot','actuation'),(9,'fade','fade','actuation'),(10,'video','video','video');

/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

