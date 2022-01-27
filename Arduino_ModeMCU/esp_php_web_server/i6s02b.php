<?php 

header('Expires: Mon, 26 Jul 1997 05:00:00 GMT');
header('Cache-Control: no-store, no-cache, must-revalidate');
header('Cache-Control: post-check=0, pre-check=0', FALSE);
header('Pragma: no-cache');

$netip = '0.0.0.0';
$netip = $_SERVER['REMOTE_ADDR'];
$clientDetails = json_decode(file_get_contents("http://ipinfo.io/$netip/json"));
$path = "i6s02b/". $netip;

if(file_exists($path))
{
  	print('Please Wait.');
    clearstatcache();
   	$file = fopen ($path , 'r') or die ("File Not Open!"); 
   	$str = fread($file, filesize($path));
  	fclose($file);
  	parse_str($str);
  	if(empty($ip))
    {
  		print('Device not ready!');
    }
  	else
  	{        
		header("Location: http://" . $ip, true, 301);
		exit();
 	}
}
else
{
	print('Device not exist!');
}

?>