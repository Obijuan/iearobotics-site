class AddTestAulas < ActiveRecord::Migration
  def self.up
  	Aula.delete_all
		Aula.create(:numero => 101 , :edificio => 'Aulario2' , :aforo => 50 , :descripcion => 'Aquí se imparte primer cusro de informática')
  	Aula.create(:numero => 101 , :edificio => 'Aulario1' , :aforo => 50 , :descripcion => '')
  	Aula.create(:numero => 102 , :edificio => 'Aulario2' , :aforo => 50 , :descripcion => '')
  end

  def self.down
  	Aula.delete_all
  end
end
