<?php 

$ip = $_GET["ip"];
$device = $_GET["device"];
$mac = $_GET["mac"];

$netip = '0.0.0.0';
$netip = $_SERVER['REMOTE_ADDR'];
$clientDetails = json_decode(file_get_contents("http://ipinfo.io/$netip/json"));
$path = $device."/".$netip;

if(file_exists($path))
{
	$file = fopen ($path , 'w') or die ("File Not Open!"); 
	fwrite ($file,'ip='.$ip.'&mac='.$mac) ;
 	print ('OK File.'); 
}
else
{
	touch ($path) or die ("File Not Create!") ; 
	$file = fopen ($path , 'w') or die ("File Not Open!"); 
	fwrite ($file,'ip='.$ip.'&mac='.$mac) ;
 	print ('OK New File.'); 
}

?>