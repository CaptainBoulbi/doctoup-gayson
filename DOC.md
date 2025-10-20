<if cond="condition"> </if>
ex : <if cond="$person.age <= 18"/> miam : <get person.age/> </if> 

<set name_var="value"/>
ex : <set x="1"/>
<set person age="12" bonom="true" prenom[0]="gilbert" prenom[1]="caca" location.adrresse="la ba" location.pays[0]="fr" location.pays[1]="es"/>

<get person.prenom[0]/>

<for ini="$i = 0" cond="$i < 5" step="$i = $i + 1"> <get person.prenom[i]/> </for>
=
 gilbet  caca  undefined  undefined  undefined 

<while cond="$i == 0"> <get person.prenom[i]/> </while>

<set totofun name age sex="default">
mon nom : <get name>
j'ai <get age> ans
j'aime le caca de <get sex>
</set>

<get totofun name="toto" age="$persone.age"/>
=
mon nom : toto
j'ai 12 ans
j'aime le caca de default
