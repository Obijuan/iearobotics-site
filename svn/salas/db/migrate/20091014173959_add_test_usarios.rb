class AddTestUsarios < ActiveRecord::Migration
  def self.up
  	Usuario.delete_all
  	Usuario.create(:nick => 'admin' , :password => "hola", :password_confirmation => "hola", :nombre => 'Adminitrador' , :apellidos => 'Adminitrador' , :tipo_usuario => "administrador", :autorizado => true)
		Usuario.create(:nick => 'jjimenez' , :password => "hola", :password_confirmation => "hola", :nombre => 'Javier' , :apellidos => 'Jimenez Valero' , :tipo_usuario => "supervisor", :autorizado => true)
  	Usuario.create(:nick => 'gmanzanera' , :password => "hola", :password_confirmation => "hola", :nombre => 'Gonzalo' , :apellidos => 'Manzanera' , :tipo_usuario => "supervisor", :autorizado => true)
  	Usuario.create(:nick => 'jsanz' , :password => "hola", :password_confirmation => "hola", :nombre => 'Juan' , :apellidos => 'sanz' , :tipo_usuario => "supervisor", :autorizado => true)
  	Usuario.create(:nick => 'cberiso' , :password => "hola", :password_confirmation => "hola", :nombre => 'Carlos' , :apellidos => 'Beriso' , :tipo_usuario => "usuario normal", :autorizado => true)
  	Usuario.create(:nick => 'cenit1' , :password => "hola", :password_confirmation => "hola", :nombre => 'Cesar' , :apellidos => 'Nieto' , :tipo_usuario => "usuario normal", :autorizado => true)
  	Usuario.create(:nick => 'jcenteno' , :password => "aux", :password_confirmation => "aux", :nombre => 'Jose' , :apellidos => 'Centeno' , :tipo_usuario => "usuario normal", :autorizado => true)

  end

  def self.down
  	Usuario.delete_all
  end
end
