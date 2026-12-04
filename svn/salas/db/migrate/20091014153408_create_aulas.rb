class CreateAulas < ActiveRecord::Migration
  def self.up
    create_table :aulas do |t|
      t.integer :numero
      t.string :edificio
      t.integer :aforo
      t.text :descripcion

      t.timestamps
    end
  end

  def self.down
    drop_table :aulas
  end
end
