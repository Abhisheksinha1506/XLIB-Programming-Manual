SELECT referenced_name, 
		 referenced_type, 
		 referenced_owner, 
		 referenced_link_name
  FROM user_dependencies
 WHERE name = UPPER ('&1');
