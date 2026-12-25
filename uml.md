## Why UML
to represent the idea of the application flow intuitively 
## Types of uml
* Structural (static) - structure of the components -> we will study class diagram
* Behavioural  - how the components of the application interact with each other  -> sequence diagram
> *There are 7 structural and 7 behavioural UML diagrams. But we will study only 2. These cover 99% of cases, rest are very specific to the use case*

## Class Diagram (Type of Structural) (Very important)
This is basically a representation of all the code , how the objects are modelled into classes what data each class holds and which are coupled , to overall show blueprint of the code

### Class Structure

![Class Diagram](assets\classDiagram.png)
Denotions:  
(-) -> private  
(#) -> protected  
(+) -> public  
(~) -> package default  

Interfaces are marked <<interface>>, and abstract class names are in italics or <<abstract>> over the diagram.

### Association / Connection

Associations are to two types:
* Class Associations -> Inheritance (is-a relation) (arrow : --|>) 
* Object Associations -> Simple Association, Aggregation, Composition (has-a relationship)

#### Simple Association
Two or more class objects - Simply know each other ,   
like `Person` and `House`  
`Customer` and `Order`  
`Customer` and `Clothes`  
Reprensented with simple arrow ( --->)

#### Aggregation
Other objects combine to form another big object(container/parent object), but can exist independently  
We use (----<> ) diamond arrow , diamond towards the parent object
![aggregation Example](assets\aggregation.png)


#### Composition
All individual objects cannot exist without the parent object  
like `Order` and `OrderItem`  
`Online Match` and `MatchResult`  
We use (----◆ ) filled diamond arrow , diamond towards the parent object

### Sequence Diagram
Shows Communication/Interaction between objects


1) Lifeline - Represnted using dotted lines, how long a object exists
2) Activation Bar - Duration for which object is active , means it does message communication with other objects
3) Messages - Synchronous and Asynchronous,Create Message and destroy message,lost meesage and found message











